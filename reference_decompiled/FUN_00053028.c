
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00053028(void)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  uint uVar6;
  bool bVar7;
  int iVar8;
  long lVar9;
  ulong uVar10;
  ulong uVar11;
  long lVar12;
  uint uVar13;
  undefined4 uVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  undefined8 uVar19;
  float fVar21;
  float fVar22;
  undefined1 auVar20 [16];
  float fVar23;
  undefined8 local_60;
  undefined8 uStack_58;
  undefined8 local_50;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_00168028;
  iVar8 = FUN_00044168();
  if ((((iVar8 == 0) || (iVar8 = FUN_00070314(), iVar8 == 0)) ||
      (lVar9 = FUN_0007011c(), lVar9 == 0)) || (lVar9 = FUN_00070754(), lVar9 == 0))
  goto LAB_0005308c;
  FUN_000716a0();
  iVar8 = FUN_00073ff4();
  if (iVar8 == 0) goto LAB_0005308c;
  FUN_000716a0();
  uVar10 = FUN_0007c660();
  if (((uVar10 >> 0x20 == 0) || (uVar11 = FUN_0007011c(), uVar10 == uVar11)) ||
     ((DAT_0016c394 & 1) == 0)) goto LAB_0005308c;
  lVar9 = FUN_0000516c();
  *(undefined4 *)(lVar9 + 0x80) = 0x40a00000;
  *(undefined8 *)(lVar9 + 0x34) = 0x41200000;
  *(undefined8 *)(lVar9 + 0x2c) = 0x41200000;
  *(undefined8 *)(lVar9 + 0x44) = 0x41000000;
  *(undefined8 *)(lVar9 + 8) = 0x4120000041400000;
  *(undefined8 *)(lVar9 + 0x10) = 0x41800000;
  *(undefined8 *)(lVar9 + 0x3c) = 0x40c0000041100000;
  *(undefined8 *)(lVar9 + 0x54) = 0x4080000040c00000;
  *(undefined8 *)(lVar9 + 0x4c) = 0x40a0000041000000;
  *(undefined8 *)(lVar9 + 0x74) = 0x40c0000040a00000;
  *(undefined1 *)(lVar9 + 0xbe) = 1;
  *(undefined1 *)(lVar9 + 0xbc) = 1;
  lVar12 = FUN_00007b54();
  fVar15 = *(float *)(lVar12 + 0xb8);
  fVar23 = *(float *)(lVar12 + 0xbc);
  fVar18 = 1.0;
  if (((uint)fVar23 >> 0x17 & 0xff) < 0xff && ((uint)fVar15 >> 0x17 & 0xff) < 0xff) {
    if (fVar23 <= fVar15) {
      fVar23 = fVar15;
    }
    fVar18 = 1.0;
    if ((1.0 <= fVar23) && (fVar18 = 4.0, fVar23 <= 4.0)) {
      fVar18 = fVar23;
    }
  }
  *(float *)(lVar9 + 0xc4) = 0.16 / fVar18;
  *(undefined8 *)(lVar9 + 0xf0) = 0x3e23d70a3d3851ec;
  *(undefined8 *)(lVar9 + 0xe8) = 0x3d23d70a3d23d70a;
  *(undefined8 *)(lVar9 + 0x100) = 0;
  *(undefined8 *)(lVar9 + 0xf8) = 0;
  *(undefined8 *)(lVar9 + 0x280) = 0;
  *(undefined8 *)(lVar9 + 0x278) = 0;
  *(undefined8 *)(lVar9 + 0x120) = 0;
  *(undefined8 *)(lVar9 + 0x118) = 0;
  *(undefined8 *)(lVar9 + 0x130) = 0;
  *(undefined8 *)(lVar9 + 0x128) = 0;
  *(undefined8 *)(lVar9 + 0x290) = 0x3e19999a3f800000;
  *(undefined8 *)(lVar9 + 0x288) = 0x3f8000003f800000;
  *(undefined8 *)(lVar9 + 0x2a0) = 0x3e8000003f800000;
  *(undefined8 *)(lVar9 + 0x298) = 0x3f8000003f800000;
  uVar19 = _DAT_0016c290;
  *(undefined8 *)(lVar9 + 0x3e0) = uRam000000000016c298;
  *(undefined8 *)(lVar9 + 0x3d8) = uVar19;
  uVar19 = _DAT_0016c2f0;
  *(undefined8 *)(lVar9 + 0x3c0) = uRam000000000016c2f8;
  *(undefined8 *)(lVar9 + 0x3b8) = uVar19;
  uVar19 = _DAT_0016c260;
  *(undefined8 *)(lVar9 + 0xd0) = uRam000000000016c268;
  *(undefined8 *)(lVar9 + 200) = uVar19;
  uVar19 = _DAT_0016c278;
  *(undefined8 *)(lVar9 + 0xe0) = uRam000000000016c280;
  *(undefined8 *)(lVar9 + 0xd8) = uVar19;
  uVar19 = _DAT_0016c2c0;
  *(undefined8 *)(lVar9 + 0x140) = uRam000000000016c2c8;
  *(undefined8 *)(lVar9 + 0x138) = uVar19;
  uVar3 = uRam000000000016c2e0;
  uVar2 = _DAT_0016c2d8;
  *(undefined8 *)(lVar9 + 0x150) = uRam000000000016c2e0;
  *(undefined8 *)(lVar9 + 0x148) = uVar2;
  uVar5 = uRam000000000016c2f8;
  uVar4 = _DAT_0016c2f0;
  *(undefined8 *)(lVar9 + 0x160) = uRam000000000016c2f8;
  *(undefined8 *)(lVar9 + 0x158) = uVar4;
  *(undefined8 *)(lVar9 + 0x180) = 0x3d4ccccd3f800000;
  *(undefined8 *)(lVar9 + 0x178) = 0x3f8000003f800000;
  *(undefined8 *)(lVar9 + 0x170) = 0x3d4ccccd3f800000;
  *(undefined8 *)(lVar9 + 0x168) = 0x3f8000003f800000;
  uVar1 = uRam000000000016c298;
  uVar19 = _DAT_0016c290;
  *(undefined8 *)(lVar9 + 0x200) = uRam000000000016c298;
  *(undefined8 *)(lVar9 + 0x1f8) = uVar19;
  *(undefined8 *)(lVar9 + 0x1f0) = uVar1;
  *(undefined8 *)(lVar9 + 0x1e8) = uVar19;
  uVar19 = _DAT_0016c2a8;
  *(undefined8 *)(lVar9 + 0x210) = uRam000000000016c2b0;
  *(undefined8 *)(lVar9 + 0x208) = uVar19;
  uVar19 = _DAT_0016c2c0;
  *(undefined8 *)(lVar9 + 0x220) = uRam000000000016c2c8;
  *(undefined8 *)(lVar9 + 0x218) = uVar19;
  *(undefined8 *)(lVar9 + 0x230) = uVar3;
  *(undefined8 *)(lVar9 + 0x228) = uVar2;
  *(undefined8 *)(lVar9 + 0x240) = uVar5;
  *(undefined8 *)(lVar9 + 0x238) = uVar4;
  *(undefined8 *)(lVar9 + 0x250) = uVar3;
  *(undefined8 *)(lVar9 + 0x248) = uVar2;
  *(undefined8 *)(lVar9 + 0x260) = uVar5;
  *(undefined8 *)(lVar9 + 600) = uVar4;
  uVar19 = _DAT_0016c2f0;
  *(undefined8 *)(lVar9 + 0x270) = uRam000000000016c2f8;
  *(undefined8 *)(lVar9 + 0x268) = uVar19;
  *(undefined8 *)(lVar9 + 0x1b0) = 0x3d75c28f00000000;
  *(undefined8 *)(lVar9 + 0x1a8) = 0;
  *(undefined8 *)(lVar9 + 0x1c0) = 0x3e99999a3f800000;
  *(undefined8 *)(lVar9 + 0x1b8) = 0x3f8000003f800000;
  *(undefined8 *)(lVar9 + 0x1d0) = 0x3ef5c28f3f800000;
  *(undefined8 *)(lVar9 + 0x1c8) = 0x3f8000003f800000;
  *(undefined8 *)(lVar9 + 0x1e0) = 0x3f59999a3f800000;
  *(undefined8 *)(lVar9 + 0x1d8) = 0x3f28f5c33eae147b;
  auVar20 = _DAT_0016c308;
  *(long *)(lVar9 + 0x110) = DAT_0016c308._8_8_;
  *(long *)(lVar9 + 0x108) = auVar20._0_8_;
  lVar9 = FUN_00007b54();
  fVar23 = 0.5;
  if (((((uint)_DAT_0016c3cc >> 0x17 & 0xff) < 0xff) && (fVar23 = 0.0, 0.0 <= _DAT_0016c3cc)) &&
     (fVar23 = 1.0, _DAT_0016c3cc <= 1.0)) {
    fVar23 = _DAT_0016c3cc;
  }
  fVar15 = *(float *)(lVar9 + 8);
  fVar22 = *(float *)(lVar9 + 0xc);
  fVar18 = 0.5;
  if (((((uint)DAT_0016c3d0 >> 0x17 & 0xff) < 0xff) && (fVar18 = 0.0, 0.0 <= DAT_0016c3d0)) &&
     (fVar18 = 1.0, DAT_0016c3d0 <= 1.0)) {
    fVar18 = DAT_0016c3d0;
  }
  fVar16 = fVar22;
  if (fVar15 <= fVar22) {
    fVar16 = fVar15;
  }
  fVar16 = fVar16 * 0.5;
  if (fVar16 <= 0.0) {
    fVar16 = 0.0;
  }
  if (12.0 <= fVar16) {
    fVar16 = 12.0;
  }
  uVar19 = NEON_fmov(0xc1c00000,4);
  fVar17 = fVar15 + (float)uVar19;
  fVar21 = fVar22 + (float)((ulong)uVar19 >> 0x20);
  uVar10 = CONCAT44(fVar21,fVar17);
  uVar11 = CONCAT44(-(uint)((int)((uint)(640.0 <= fVar15) << 0x1f) < 0),
                    -(uint)((int)((uint)(640.0 <= fVar15) << 0x1f) < 0)) & 0x65000007fc0000 ^
           0x43d2000043dc0000;
  uVar10 = uVar10 ^ (uVar10 ^ uVar11) &
                    ~CONCAT44(-(uint)(fVar21 < (float)(uVar11 >> 0x20)),
                              -(uint)(fVar17 < (float)uVar11));
  uVar11 = NEON_fmov(0x3f800000,4);
  uVar11 = uVar11 ^ (uVar11 ^ uVar10) &
                    CONCAT44(-(uint)((float)(uVar11 >> 0x20) < (float)(uVar10 >> 0x20)),
                             -(uint)((float)uVar11 < (float)uVar10));
  local_60 = uVar11;
  FUN_0000bea8(&local_60,1);
  fVar15 = (fVar15 - (float)uVar11) - fVar16 * 2.0;
  fVar22 = (fVar22 - (float)(uVar11 >> 0x20)) - fVar16 * 2.0;
  uVar10 = CONCAT44(-(uint)(0.0 < fVar22),-(uint)(0.0 < fVar15)) & CONCAT44(fVar22,fVar15);
  local_60 = CONCAT44(fVar16 + fVar18 * (float)(uVar10 >> 0x20),fVar16 + fVar23 * (float)uVar10);
  local_50 = 0;
  FUN_00013c78(&local_60,1,&local_50);
  iVar8 = FUN_0000bed4("ROS HARIKI | CHEATTOY PRO",0,0x2f);
  if (iVar8 != 0) {
    FUN_00013d68();
    auVar20 = NEON_fmov(0x3f800000,4);
    uStack_58 = auVar20._8_8_;
    local_60 = auVar20._0_8_;
    FUN_0002dd24(&local_60,"TELEGRAM : @IOSCHEATTOY");
    fVar23 = (float)FUN_00013c64();
    FUN_000144fc(fVar23 + -36.0,0xbf800000);
    local_60 = 0x41b0000041c00000;
    iVar8 = FUN_0002e91c("X##close",&local_60);
    if (iVar8 != 0) {
      DAT_0016c394 = 0;
    }
    FUN_00013d68();
    FUN_0002f684();
    DAT_0016c398 = DAT_0016c398 & ((int)DAT_0016c398 >> 0x1f ^ 0xffffffffU);
    if (2 < (int)DAT_0016c398) {
      DAT_0016c398 = 3;
    }
    fVar23 = (float)FUN_00012330();
    uVar13 = 4;
    if (fVar23 < 420.0) {
      uVar13 = 3;
    }
    lVar9 = FUN_0000516c();
    uVar6 = DAT_0016c398;
    fVar18 = *(float *)(lVar9 + 0x4c);
    if (DAT_0016c398 == 0) {
      uStack_58 = DAT_000872c0._8_8_;
      local_60 = (ulong)DAT_000872c0;
      FUN_000052a0(0x15,&local_60);
    }
    local_60 = CONCAT44(0x42000000,(fVar23 - (float)(uVar13 - 1) * fVar18) / (float)uVar13);
    iVar8 = FUN_0002e91c("ESP",&local_60);
    uVar13 = DAT_0016c398;
    if (iVar8 != 0) {
      DAT_0016c398 = 0;
    }
    bVar7 = iVar8 != 0 && uVar13 != 0;
    if (uVar6 == 0) {
      FUN_000053e0(1);
    }
    uVar13 = 4;
    if (fVar23 < 420.0) {
      uVar13 = 3;
    }
    FUN_000144fc(ZEXT816(0),0xbf800000);
    lVar9 = FUN_0000516c();
    uVar6 = DAT_0016c398;
    fVar18 = *(float *)(lVar9 + 0x4c);
    if (DAT_0016c398 == 1) {
      uStack_58 = DAT_000872c0._8_8_;
      local_60 = (ulong)DAT_000872c0;
      FUN_000052a0(0x15,&local_60);
    }
    local_60 = CONCAT44(0x42000000,(fVar23 - (float)(uVar13 - 1) * fVar18) / (float)uVar13);
    iVar8 = FUN_0002e91c("Aim",&local_60);
    if (iVar8 != 0) {
      bVar7 = DAT_0016c398 != 1;
      DAT_0016c398 = 1;
    }
    if (uVar6 == 1) {
      FUN_000053e0(1);
    }
    uVar13 = 4;
    if (fVar23 < 420.0) {
      uVar13 = 3;
    }
    FUN_000144fc(ZEXT816(0),0xbf800000);
    lVar9 = FUN_0000516c();
    uVar6 = DAT_0016c398;
    fVar18 = *(float *)(lVar9 + 0x4c);
    if (DAT_0016c398 == 2) {
      uStack_58 = DAT_000872c0._8_8_;
      local_60 = (ulong)DAT_000872c0;
      FUN_000052a0(0x15,&local_60);
    }
    local_60 = CONCAT44(0x42000000,(fVar23 - (float)(uVar13 - 1) * fVar18) / (float)uVar13);
    iVar8 = FUN_0002e91c("Memory",&local_60);
    if (iVar8 != 0) {
      bVar7 = DAT_0016c398 != 2;
      DAT_0016c398 = 2;
    }
    if (uVar6 == 2) {
      FUN_000053e0(1);
    }
    uVar13 = 4;
    if (fVar23 < 420.0) {
      uVar13 = 1;
    }
    else {
      FUN_000144fc(ZEXT816(0),0xbf800000);
    }
    lVar9 = FUN_0000516c();
    uVar6 = DAT_0016c398;
    fVar18 = *(float *)(lVar9 + 0x4c);
    if (DAT_0016c398 == 3) {
      uStack_58 = DAT_000872c0._8_8_;
      local_60 = (ulong)DAT_000872c0;
      FUN_000052a0(0x15,&local_60);
    }
    local_60 = CONCAT44(0x42000000,(fVar23 - (float)(uVar13 - 1) * fVar18) / (float)uVar13);
    iVar8 = FUN_0002e91c("Settings",&local_60);
    if (iVar8 != 0) {
      bVar7 = DAT_0016c398 != 3;
      DAT_0016c398 = 3;
    }
    if (uVar6 == 3) {
      FUN_000053e0(1);
    }
    FUN_0002f684();
    local_60 = 0;
    FUN_00012370("##controls",&local_60,0,0);
    if (bVar7) {
LAB_000537e4:
      FUN_00014e28();
      DAT_0016c3d4 = 0.0;
    }
    else if (DAT_0016c3d4 != 0.0) {
      FUN_00014df0();
      FUN_00014e04();
      goto LAB_000537e4;
    }
    if (DAT_0016c398 - 1 < 2) {
      fVar23 = (float)FUN_00012330();
      uVar14 = 2;
      if (fVar23 < 560.0) {
        uVar14 = 1;
      }
    }
    else {
      uVar14 = 1;
    }
    local_60 = 0x4080000040a00000;
    FUN_0000558c(0x11,&local_60);
    local_60 = 0;
    iVar8 = FUN_00027e28("##card_grid",uVar14,0x408000,&local_60);
    if (iVar8 != 0) {
      if ((int)DAT_0016c398 < 2) {
        if ((DAT_0016c398 == 0) || (DAT_0016c398 != 1)) {
LAB_00053898:
          FUN_000538d8();
        }
        else {
          FUN_00053d04(uVar14);
        }
      }
      else if (DAT_0016c398 == 2) {
        FUN_000540d4(uVar14);
      }
      else {
        if (DAT_0016c398 != 3) goto LAB_00053898;
        FUN_0005443c();
      }
      FUN_0002a534();
    }
    FUN_000056f0(1);
    FUN_00012430();
  }
  FUN_00011480();
  if ((DAT_0016c364 & 1) == 0) {
    DAT_0016c380 = 0;
  }
LAB_0005308c:
  if (*(long *)PTR____stack_chk_guard_00168028 != local_48) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}

