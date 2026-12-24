
void FUN_0004abac(float param_1)

{
  int iVar1;
  undefined8 *puVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  int iVar7;
  ulong uVar8;
  undefined8 uVar9;
  long lVar10;
  undefined8 *puVar11;
  float fVar12;
  double local_e0;
  undefined8 *local_d8;
  undefined8 *local_d0;
  long local_c8;
  void *local_c0;
  void *local_b8;
  long local_b0;
  long local_a8;
  long local_a0;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_00168028;
  bVar3 = false;
  bVar5 = false;
  bVar6 = false;
  if (((uint)param_1 >> 0x17 & 0xff) < 0xff) {
    bVar3 = false;
    bVar5 = false;
    bVar6 = true;
    if (!NAN(param_1)) {
      bVar3 = param_1 < 1.4;
      bVar5 = param_1 == 1.4;
      bVar6 = false;
    }
  }
  bVar4 = true;
  if ((bVar5 || bVar3 != bVar6) && (bVar4 = false, !NAN(param_1))) {
    bVar4 = param_1 < 1.4;
  }
  fVar12 = 1.4;
  if (!bVar4) {
    fVar12 = param_1;
  }
  DAT_0016c1f8 = fVar12;
  std::mutex::lock();
  if (DAT_001705c8 == '\0') {
    DAT_001705d1 = 1;
    FUN_0003f120(&local_c0);
    FUN_000414e0(&local_d8,&local_c0,3,0xc09f400000000000,3,0x3ff199999999999a,0x100,
                 0xffffffffffffffff);
    DAT_001705d8 = (long)local_d0 - (long)local_d8 >> 3;
    local_e0 = (double)fVar12;
    FUN_00041aa4();
    puVar2 = local_d0;
    if (local_d8 == local_d0) {
      lVar10 = 0;
    }
    else {
      lVar10 = 0;
      puVar11 = local_d8;
      do {
        uVar9 = *puVar11;
        local_a8 = 0;
        iVar7 = FUN_0003ebf4(uVar9,&local_a8,8);
        iVar1 = 0;
        if (local_a8 == 0x3ff199999999999a) {
          iVar1 = iVar7;
        }
        if (iVar1 != 0) {
          uVar8 = FUN_00041c20(&DAT_00170570,uVar9,&local_e0,8);
          lVar10 = lVar10 + (uVar8 & 0xffffffff);
        }
        puVar11 = puVar11 + 1;
      } while (puVar11 != puVar2);
    }
    DAT_001705d2 = DAT_001705c8;
    DAT_001705d1 = 0;
    DAT_001705e0 = lVar10;
    _snprintf((char *)&local_a8,0x40,"ACTIVE (%.1fx)");
    std::string::assign(&DAT_001705e8);
    if (local_d8 != (undefined8 *)0x0) {
      local_d0 = local_d8;
      operator_delete(local_d8,local_c8 - (long)local_d8);
    }
    if (local_c0 != (void *)0x0) {
      local_b8 = local_c0;
      operator_delete(local_c0,local_b0 - (long)local_c0);
    }
  }
  else {
    local_c0 = (void *)(double)fVar12;
    FUN_00042ac4(&DAT_00170570,&local_c0,8);
    FUN_000424f8(&local_a8,&DAT_00170570);
    DAT_001705e0 = local_a0;
    _snprintf((char *)&local_a8,0x40,"ACTIVE (%.1fx)");
    std::string::assign(&DAT_001705e8);
  }
  std::mutex::unlock();
  if (*(long *)PTR____stack_chk_guard_00168028 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

