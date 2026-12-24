
/* WARNING: Removing unreachable block (ram,0x0004bca4) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0004bac8(void)

{
  byte bVar1;
  ulong uVar2;
  undefined8 uVar3;
  ulong *puVar4;
  ulong *puVar5;
  bool bVar6;
  int iVar7;
  int iVar8;
  long lVar9;
  ulong uVar10;
  ulong uVar11;
  ulong *puVar12;
  ulong uVar13;
  undefined8 *puVar14;
  undefined8 *puVar15;
  ulong *puVar16;
  ulong uVar17;
  undefined8 *puVar18;
  undefined8 *puVar19;
  float local_148;
  undefined4 uStack_144;
  undefined7 local_138;
  char cStack_131;
  void *local_130;
  undefined8 uStack_128;
  ulong local_120;
  undefined4 *local_110;
  undefined4 *local_108;
  undefined4 *local_100;
  undefined4 local_f4;
  ulong *local_f0;
  ulong *local_e8;
  long local_e0;
  undefined8 *local_d8;
  undefined8 *local_d0;
  undefined8 *local_c8;
  undefined **local_c0;
  ulong uStack_b8;
  ulong local_b0;
  undefined ***local_a8;
  undefined **local_a0;
  undefined **ppuStack_98;
  ulong local_90;
  undefined ***local_88;
  long local_80;
  
  local_80 = *(long *)PTR____stack_chk_guard_00168028;
  std::mutex::lock();
  if ((((DAT_00171709 == '\0') || (iVar7 = FUN_0003eefc(2), iVar7 == 0)) ||
      (iVar7 = FUN_00070314(), iVar7 == 0)) ||
     ((lVar9 = FUN_0007011c(), lVar9 == 0 || (lVar9 = FUN_00070754(), lVar9 == 0))))
  goto LAB_0004c198;
  FUN_000716a0();
  iVar7 = FUN_00073ff4();
  if (iVar7 == 0) goto LAB_0004c198;
  FUN_000716a0();
  uVar10 = FUN_0007c660();
  if ((uVar10 >> 0x20 == 0) || (uVar11 = FUN_0007011c(), uVar10 == uVar11)) goto LAB_0004c198;
  _DAT_001707e0 = 0x101;
  puVar15 = DAT_00171620;
  if ((undefined8 **)DAT_00171620 != &DAT_00171628) {
    do {
      uVar3 = puVar15[4];
      local_a0 = (undefined **)((ulong)local_a0 & 0xffffffff00000000);
      local_d8 = (undefined8 *)((ulong)local_d8 & 0xffffffff00000000);
      iVar8 = FUN_0003ebf4(puVar15[5],&local_a0,4);
      iVar7 = 0;
      if ((int)local_a0 == 0xbf7d) {
        iVar7 = iVar8;
      }
      if ((iVar7 == 0) || (uVar10 = FUN_0003ebf4(uVar3,&local_d8,4), (uVar10 & 1) == 0)) {
LAB_0004bc60:
        std::to_string(puVar15[4]);
        puVar12 = (ulong *)std::string::insert((ulong)&local_d8,(char *)0x0);
        ppuStack_98 = (undefined **)puVar12[1];
        local_a0 = (undefined **)*puVar12;
        local_90 = puVar12[2];
        puVar12[1] = 0;
        puVar12[2] = 0;
        *puVar12 = 0;
        FUN_00043fb8(&local_a0);
        if ((long)local_c8 < 0) {
          operator_delete(local_d8,(ulong)local_c8 & 0x7fffffffffffffff);
        }
        puVar19 = (undefined8 *)puVar15[1];
        puVar14 = puVar15;
        if ((undefined8 *)puVar15[1] == (undefined8 *)0x0) {
          do {
            puVar18 = (undefined8 *)puVar14[2];
            bVar6 = puVar14 != (undefined8 *)*puVar18;
            puVar14 = puVar18;
          } while (bVar6);
        }
        else {
          do {
            puVar18 = puVar19;
            puVar19 = (undefined8 *)*puVar18;
          } while ((undefined8 *)*puVar18 != (undefined8 *)0x0);
        }
        if (DAT_00171620 == puVar15) {
          DAT_00171620 = puVar18;
        }
        DAT_00171630 = DAT_00171630 + -1;
        FUN_00047834(DAT_00171628,puVar15);
        operator_delete(puVar15,0x30);
      }
      else {
        bVar6 = true;
        if ((local_d8._0_4_ != 450.0) && (bVar6 = false, !NAN(local_d8._0_4_))) {
          bVar6 = local_d8._0_4_ == 100.0;
        }
        if (!bVar6) goto LAB_0004bc60;
        puVar19 = (undefined8 *)puVar15[1];
        if ((undefined8 *)puVar15[1] == (undefined8 *)0x0) {
          do {
            puVar18 = (undefined8 *)puVar15[2];
            bVar6 = puVar15 != (undefined8 *)*puVar18;
            puVar15 = puVar18;
          } while (bVar6);
        }
        else {
          do {
            puVar18 = puVar19;
            puVar19 = (undefined8 *)*puVar18;
          } while ((undefined8 *)*puVar18 != (undefined8 *)0x0);
        }
      }
      puVar15 = puVar18;
    } while ((undefined8 **)puVar18 != &DAT_00171628);
  }
  local_a0 = &PTR_FUN_00168b38;
  local_88 = &local_a0;
  FUN_000434e8(&DAT_00170780,&local_a0,0);
  if (local_88 == &local_a0) {
    lVar9 = 0x20;
LAB_0004bd54:
    (**(code **)((long)*local_88 + lVar9))();
  }
  else if (local_88 != (undefined ***)0x0) {
    lVar9 = 0x28;
    goto LAB_0004bd54;
  }
  if ((DAT_001707d8 & 1) == 0) {
    FUN_00041aa4(&DAT_00170780);
  }
  FUN_0003f120(&local_a0);
  local_d8 = operator_new(0x20);
  local_d0 = local_d8 + 4;
  local_d8[1] = 0xbf7d;
  *local_d8 = 1;
  local_d8[3] = 0x43e10000;
  local_d8[2] = 1;
  local_c8 = local_d0;
  FUN_00040dc8(&local_f0,&local_a0,&local_d8,1,0x200,0xffffffffffffffff,0);
  local_f4 = 0x42c80000;
  local_110 = operator_new(4);
  puVar5 = local_e8;
  local_108 = local_110 + 1;
  *local_110 = 0x42c80000;
  puVar12 = local_f0;
  local_100 = local_108;
  if (local_f0 != local_e8) {
LAB_0004be18:
    uVar10 = *puVar12;
    puVar15 = DAT_00171628;
    if (DAT_00171709 != '\0') {
      for (; puVar15 != (undefined8 *)0x0; puVar15 = (undefined8 *)*puVar15) {
        if ((ulong)puVar15[4] <= uVar10) {
          if (uVar10 <= (ulong)puVar15[4]) goto LAB_0004be0c;
          puVar15 = puVar15 + 1;
        }
      }
      uVar11 = 0;
      if (0x1ff < uVar10) {
        uVar11 = uVar10 - 0x200;
      }
      uVar13 = uVar10 + 0x200;
      if (0xfffffffffffffdff < uVar10) {
        uVar13 = 0xffffffffffffffff;
      }
      if (3 < uVar13 - uVar11) {
        uVar17 = uVar10;
        if (0xfffffffffffffdfe < uVar10) {
          uVar17 = 0xfffffffffffffdff;
        }
        uVar2 = uVar10;
        if (0x1ff < uVar10) {
          uVar2 = 0x200;
        }
        uVar17 = ((uVar17 + uVar2) - uVar10) + 0x1fc;
        while( true ) {
          local_130 = (void *)((ulong)local_130 & 0xffffffff00000000);
          iVar8 = FUN_0003ebf4(uVar11,&local_130,4);
          iVar7 = 0;
          if ((int)local_130 == 0xbf7d) {
            iVar7 = iVar8;
          }
          if (iVar7 != 0) break;
          uVar11 = uVar11 + 4;
          if ((uVar13 < uVar11) || (bVar6 = uVar17 < 4, uVar17 = uVar17 - 4, bVar6))
          goto LAB_0004be0c;
        }
        if (uVar11 != 0) {
          local_130 = (void *)((ulong)local_130 & 0xffffffff00000000);
          local_148 = 0.0;
          iVar8 = FUN_0003ebf4(uVar11,&local_130,4);
          iVar7 = 0;
          if ((int)local_130 == 0xbf7d) {
            iVar7 = iVar8;
          }
          if ((((iVar7 != 0) && (uVar13 = FUN_0003ebf4(uVar10,&local_148,4), (uVar13 & 1) != 0)) &&
              ((local_148 == 450.0 || (local_148 == 100.0)))) &&
             (iVar7 = FUN_00041c20(&DAT_00170780,uVar10,&local_f4,4), puVar4 = DAT_001707c0,
             DAT_001707c0 != DAT_001707c8)) goto LAB_0004bf54;
        }
      }
      goto LAB_0004be0c;
    }
  }
LAB_0004c0f4:
  DAT_001707e8 = DAT_00171630;
  DAT_001707f0 = DAT_00171630;
  DAT_001707e2 = DAT_001707d8;
  _DAT_001707e0 = _DAT_001707e0 & 0xff;
  std::string::assign(&DAT_001707f8);
  _DAT_001707e0 = _DAT_001707e0 & 0xff00;
  if (local_110 != (undefined4 *)0x0) {
    local_108 = local_110;
    operator_delete(local_110,(long)local_100 - (long)local_110);
  }
  if (local_f0 != (ulong *)0x0) {
    local_e8 = local_f0;
    operator_delete(local_f0,local_e0 - (long)local_f0);
  }
  if (local_d8 != (undefined8 *)0x0) {
    local_d0 = local_d8;
    operator_delete(local_d8,(long)local_c8 - (long)local_d8);
  }
  if (local_a0 != (undefined **)0x0) {
    ppuStack_98 = local_a0;
    operator_delete(local_a0,local_90 - (long)local_a0);
  }
LAB_0004c198:
  std::mutex::unlock();
  if (*(long *)PTR____stack_chk_guard_00168028 == local_80) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
LAB_0004bf54:
  do {
    puVar16 = puVar4 + 9;
    bVar1 = 0;
    if (*puVar4 == uVar10) {
      bVar1 = (byte)puVar4[8];
    }
  } while (((bVar1 & 1) == 0) && (puVar4 = puVar16, puVar16 != DAT_001707c8));
  if ((bVar1 & 1) == 0) goto LAB_0004be0c;
  puVar15 = DAT_00171628;
  if (DAT_00171628 == (undefined8 *)0x0) {
    puVar19 = &DAT_00171628;
    puVar18 = &DAT_00171628;
  }
  else {
    do {
      while (puVar14 = puVar15, puVar19 = puVar14, uVar10 < (ulong)puVar14[4]) {
        puVar15 = (undefined8 *)*puVar14;
        puVar18 = puVar14;
        if ((undefined8 *)*puVar14 == (undefined8 *)0x0) goto LAB_0004bfcc;
      }
      if (uVar10 <= (ulong)puVar14[4]) goto LAB_0004c028;
      puVar15 = (undefined8 *)puVar14[1];
    } while ((undefined8 *)puVar14[1] != (undefined8 *)0x0);
    puVar18 = puVar14 + 1;
  }
LAB_0004bfcc:
  puVar14 = operator_new(0x30);
  puVar14[4] = uVar10;
  puVar14[5] = 0;
  *puVar14 = 0;
  puVar14[1] = 0;
  puVar14[2] = puVar19;
  *puVar18 = puVar14;
  if ((undefined8 *)*DAT_00171620 != (undefined8 *)0x0) {
    DAT_00171620 = (undefined8 *)*DAT_00171620;
  }
  FUN_00047668(DAT_00171628,puVar14);
  DAT_00171630 = DAT_00171630 + 1;
LAB_0004c028:
  puVar14[5] = uVar11;
  if (iVar7 == 0) goto LAB_0004be0c;
  std::to_string(uVar10);
  puVar15 = (undefined8 *)std::string::insert((ulong)&local_148,(char *)0x0);
  uStack_128 = puVar15[1];
  local_130 = (void *)*puVar15;
  local_120 = puVar15[2];
  puVar15[1] = 0;
  puVar15[2] = 0;
  *puVar15 = 0;
  local_c0 = &PTR_FUN_00168b80;
  uStack_b8 = uVar10;
  local_b0 = uVar11;
  local_a8 = &local_c0;
  FUN_00043a40(&local_130,uVar10,&local_110,&local_c0);
  if (local_a8 == &local_c0) {
    lVar9 = 0x20;
LAB_0004c0b4:
    (**(code **)((long)*local_a8 + lVar9))();
  }
  else if (local_a8 != (undefined ***)0x0) {
    lVar9 = 0x28;
    goto LAB_0004c0b4;
  }
  if ((long)local_120 < 0) {
    operator_delete(local_130,local_120 & 0x7fffffffffffffff);
  }
  if (cStack_131 < '\0') {
    operator_delete((void *)CONCAT44(uStack_144,local_148),
                    CONCAT17(cStack_131,local_138) & 0x7fffffffffffffff);
  }
LAB_0004be0c:
  puVar12 = puVar12 + 1;
  if (puVar12 == puVar5) goto LAB_0004c0f4;
  goto LAB_0004be18;
}

