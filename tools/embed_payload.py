"""Regenerate src/RosPayloadData.cpp from python/0xposeidon_allyours.py + all .inc scripts (AES-256-CTR + HMAC-SHA256)."""

import hashlib
import hmac
import os
import re
from pathlib import Path

from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "python" / "0xposeidon_allyours.py"
INC_SCRIPTS = (
    (ROOT / "src" / "GunScaleScript.inc", "POSEIDON_GUN"),
    (ROOT / "src" / "LootEspScript.inc", "POSEIDON_LOOT"),
    (ROOT / "src" / "NoGrassScript.inc", "POSEIDON_NOGRASS"),
    (ROOT / "src" / "BloodColorScript.inc", "POSEIDON_BLOOD"),
)
OUTPUT = ROOT / "src" / "RosPayloadData.cpp"


def get_master_key() -> bytes:
    env_hex = os.environ.get("RYOMENX_PAYLOAD_KEY", "").strip()
    if env_hex:
        key = bytes.fromhex(env_hex)
        if len(key) != 32:
            raise ValueError("RYOMENX_PAYLOAD_KEY must be 64 hex chars (32 bytes)")
        return key
    raise ValueError("Set RYOMENX_PAYLOAD_KEY to the existing server key; refusing to generate an incompatible payload")


def extract_inc_python(path: Path, tag: str) -> str:
    raw = path.read_text(encoding="utf-8").replace("\r\n", "\n")
    start_marker = f'R"{tag}(\n'
    end_marker = f'\n){tag}"'
    if start_marker not in raw or end_marker not in raw:
        raise ValueError(f"Missing {tag} raw-string delimiter in {path.name}")
    body = raw.split(start_marker, 1)[1].rsplit(end_marker, 1)[0]
    # Remove coding cookie lines so concatenated script stays valid Python 2.7/3.x.
    body = re.sub(r"^#.*coding[:=].*\n", "", body, flags=re.MULTILINE)
    return body


def build_combined_plaintext() -> bytes:
    parts = [SOURCE.read_text(encoding="utf-8").replace("\r\n", "\n")]
    for inc_path, tag in INC_SCRIPTS:
        body = extract_inc_python(inc_path, tag)
        # Validate syntax at build time.
        compile(body, str(inc_path), "exec")
        parts.append(f"\n# --- {inc_path.stem} ---\n" + body)
    combined = "\n".join(parts) + "\n"
    compile(combined, "0xposeidon_combined.py", "exec")
    return combined.encode("utf-8")


def encrypt_payload(plaintext: bytes, master_key: bytes) -> tuple[bytes, bytes, bytes]:
    enc_key = hashlib.sha256(master_key + b"enc").digest()
    mac_key = hashlib.sha256(master_key + b"mac").digest()
    iv = os.urandom(16)

    cipher = Cipher(algorithms.AES(enc_key), modes.CTR(iv))
    encryptor = cipher.encryptor()
    ciphertext = encryptor.update(plaintext) + encryptor.finalize()

    tag = hmac.new(mac_key, iv + ciphertext, hashlib.sha256).digest()
    return iv, tag, ciphertext


def format_bytes(data: bytes, per_line: int = 32) -> str:
    rows = []
    for offset in range(0, len(data), per_line):
        chunk = data[offset : offset + per_line]
        rows.append("    " + ", ".join(f"0x{byte:02x}" for byte in chunk) + ",")
    return "\n".join(rows)


def render(iv: bytes, tag: bytes, ciphertext: bytes) -> str:
    return (
        '#include "RosPayloadData.h"\n\n'
        "namespace RosPayload {\n\n"
        "const std::uint8_t kPayloadIv[16] = {\n"
        + format_bytes(iv, 16)
        + "\n};\n\n"
        "const std::uint8_t kPayloadHmac[32] = {\n"
        + format_bytes(tag, 16)
        + "\n};\n\n"
        f"const std::size_t kPayloadCiphertextLength = {len(ciphertext)}u;\n\n"
        "const std::uint8_t kPayloadCiphertext[] = {\n"
        + format_bytes(ciphertext, 32)
        + "\n};\n\n} // namespace RosPayload\n"
    )


if __name__ == "__main__":
    # Validate syntax of all Python modules at build time, but emit an empty
    # stub into RosPayloadData.cpp because the encrypted payload is streamed
    # from the license server after signed activation.
    plaintext = build_combined_plaintext()
    stub = (
        '#include "RosPayloadData.h"\n\n'
        "namespace RosPayload {\n\n"
        "const std::uint8_t kPayloadIv[16] = {0};\n"
        "const std::uint8_t kPayloadHmac[32] = {0};\n"
        "const std::size_t kPayloadCiphertextLength = 0u;\n"
        "const std::uint8_t kPayloadCiphertext[] = {0};\n\n"
        "} // namespace RosPayload\n"
    )
    OUTPUT.write_text(stub, encoding="utf-8")
    print(f"Validated {len(plaintext)} bytes (streamed from server; wrote empty stub -> {OUTPUT.name})")
