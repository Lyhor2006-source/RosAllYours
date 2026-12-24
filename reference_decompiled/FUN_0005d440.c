
void FUN_0005d440(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  byte bVar2;
  float fVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  byte bVar8;
  int iVar9;
  ulong uVar10;
  undefined8 uVar11;
  long lVar12;
  void *pvVar13;
  float fVar14;
  double dVar15;
  undefined1 uStack_e0;
  char local_df;
  char local_de;
  byte local_dd;
  void *local_c8;
  undefined7 local_b8;
  char cStack_b1;
  long local_78;
  
  local_78 = *(long *)PTR____stack_chk_guard_00168028;
  uVar10 = FUN_00070314();
  if ((uVar10 & 1) == 0) {
    if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
      FUN_0005b63c(0);
      return;
    }
    goto LAB_0005d728;
  }
  FUN_00044168();
  FUN_0005b63c();
  if (((DAT_0016c670 & 1) == 0) && (iVar9 = ___cxa_guard_acquire(&DAT_0016c670), iVar9 != 0)) {
    pvVar13 = operator_new(0x1a0);
    FUN_00066740();
    DAT_0016c668 = pvVar13;
    ___cxa_guard_release(&DAT_0016c670);
  }
  pvVar13 = DAT_0016c668;
  fVar3 = DAT_0016c378;
  bVar1 = DAT_001718d0 & DAT_0016c361;
  bVar2 = DAT_001718d0 & DAT_0016c36c;
  std::mutex::lock();
  *(byte *)((long)pvVar13 + 0x70) = bVar1;
  *(undefined1 *)((long)pvVar13 + 0x71) = 0;
  *(byte *)((long)pvVar13 + 0x72) = bVar2;
  bVar4 = false;
  bVar6 = false;
  bVar7 = false;
  if (((uint)fVar3 >> 0x17 & 0xff) < 0xff) {
    bVar4 = false;
    bVar6 = false;
    bVar7 = true;
    if (!NAN(fVar3)) {
      bVar4 = fVar3 < 1.4;
      bVar6 = fVar3 == 1.4;
      bVar7 = false;
    }
  }
  bVar5 = true;
  if ((bVar6 || bVar4 != bVar7) && (bVar5 = false, !NAN(fVar3))) {
    bVar5 = fVar3 < 1.4;
  }
  fVar14 = 1.4;
  if (!bVar5) {
    fVar14 = fVar3;
  }
  *(float *)((long)pvVar13 + 0x74) = fVar14;
  uVar11 = std::chrono::steady_clock::now();
  *(undefined8 *)((long)pvVar13 + 0x78) = uVar11;
  std::condition_variable::notify_one();
  std::mutex::unlock();
  bVar1 = DAT_001718d0 & DAT_0016c369;
  if (DAT_001718b8 != bVar1) {
    FUN_0004d698(0x3fb33333,0xf,bVar1);
    DAT_001718b8 = bVar1;
  }
  bVar1 = DAT_001718d0;
  bVar2 = DAT_0016c36d;
  lVar12 = std::chrono::steady_clock::now();
  FUN_00048ea8(&uStack_e0,6);
  bVar8 = FUN_00049ff0(DAT_0016c370);
  bVar4 = false;
  bVar1 = bVar1 & bVar2;
  dVar15 = (double)lVar12 / 1000000000.0;
  if (((((ulong)dVar15 >> 0x34 & 0x7ff) < 0x7ff && (local_df == '\0' && local_de == '\0')) &&
      (((bVar1 ^ 1) & 1) == 0)) && ((local_dd & 1) == 0)) {
    bVar4 = DAT_001718c8 <= dVar15;
  }
  if ((bool)(DAT_001718c0 != bVar1 | bVar4)) {
    DAT_001718c8 = dVar15 + 3.0;
    DAT_001718c0 = bVar1;
LAB_0005d658:
    FUN_0004d698(0x3fb33333,6);
  }
  else if ((bVar1 & bVar8) != 0) goto LAB_0005d658;
  lVar12 = std::chrono::steady_clock::now();
  DAT_00171948 = (double)lVar12 / 1000000000.0;
  DAT_0016c678 = param_3;
  DAT_0016c67c = param_4;
  DAT_00171950 = param_1;
  DAT_00171954 = param_2;
  if (cStack_b1 < '\0') {
    operator_delete(local_c8,CONCAT17(cStack_b1,local_b8) & 0x7fffffffffffffff);
  }
  if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
    return;
  }
LAB_0005d728:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

