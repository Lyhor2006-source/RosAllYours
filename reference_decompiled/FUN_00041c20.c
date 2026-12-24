
void FUN_00041c20(long param_1,ulong param_2,void *param_3,ulong param_4)

{
  ulong uVar1;
  ulong *puVar2;
  ulong uVar3;
  undefined *puVar4;
  ulong *puVar5;
  code *pcVar6;
  bool bVar7;
  kern_return_t kVar8;
  int iVar9;
  ulong uVar10;
  long lVar11;
  ulong uVar12;
  void *pvVar13;
  long lVar14;
  undefined8 *puVar15;
  char *data;
  uint extraout_w8;
  undefined8 *puVar16;
  char *pcVar17;
  byte bVar18;
  uint extraout_w9;
  undefined8 *puVar19;
  long lVar20;
  char *pcVar21;
  ulong *puVar22;
  ulong uVar23;
  ulong *puVar24;
  size_t sVar25;
  ulong *puVar26;
  ulong local_c0;
  vm_size_t local_b8;
  ulong local_b0;
  ulong uStack_a8;
  void *local_a0;
  void *pvStack_98;
  void *local_90;
  void *pvStack_88;
  void *local_80;
  void *local_78;
  undefined1 local_70;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_00168028;
  local_c0 = param_2;
  uVar10 = FUN_0003eefc(2);
  if (((int)uVar10 == 0) || (uVar10 = FUN_00070314(), (int)uVar10 == 0)) goto LAB_00041cd0;
  lVar11 = FUN_0007011c();
  uVar10 = 0;
  if (lVar11 == 0) goto LAB_00041cd0;
  lVar11 = FUN_00070754();
  uVar10 = 0;
  if (lVar11 == 0) goto LAB_00041cd0;
  FUN_000716a0();
  uVar10 = FUN_00073ff4();
  if ((int)uVar10 == 0) goto LAB_00041cd0;
  FUN_000716a0();
  uVar10 = FUN_0007c660();
  if (((uVar10 >> 0x20 == 0) || (uVar12 = FUN_0007011c(), uVar10 == uVar12)) ||
     (CARRY8(param_4,param_2) || (param_3 == (void *)0x0 || param_4 == 0))) {
    uVar10 = 0;
    goto LAB_00041cd0;
  }
  std::mutex::lock();
  std::mutex::lock();
  if (DAT_0016f9e0 == (undefined8 *)0x0) {
    puVar16 = &DAT_0016f9e0;
LAB_00041d7c:
    if (puVar16 != DAT_0016f9d8) {
      puVar15 = (undefined8 *)*puVar16;
      if ((undefined8 *)*puVar16 == (undefined8 *)0x0) {
        do {
          puVar19 = (undefined8 *)puVar16[2];
          bVar7 = puVar16 == (undefined8 *)*puVar19;
          puVar16 = puVar19;
        } while (bVar7);
      }
      else {
        do {
          puVar19 = puVar15;
          puVar15 = (undefined8 *)puVar19[1];
        } while ((undefined8 *)puVar19[1] != (undefined8 *)0x0);
      }
      if (param_2 < (ulong)puVar19[5]) goto LAB_00041dc4;
    }
    local_70 = 0;
    pvStack_88 = (void *)0x0;
    local_90 = (void *)0x0;
    local_78 = (void *)0x0;
    local_80 = (void *)0x0;
    pvStack_98 = (void *)0x0;
    local_a0 = (void *)0x0;
    local_b0 = param_2;
    uStack_a8 = param_4;
    if ((long)param_4 < 0) {
                    /* WARNING: Subroutine does not return */
      FUN_00047464(&local_a0);
    }
    pvVar13 = operator_new(param_4);
    _bzero(pvVar13,param_4);
    local_a0 = pvVar13;
    pvStack_98 = (void *)((long)pvVar13 + param_4);
    local_90 = (void *)((long)pvVar13 + param_4);
    pvStack_88 = operator_new(param_4);
    local_80 = (void *)((long)pvStack_88 + param_4);
    local_78 = local_80;
    _memcpy(pvStack_88,param_3,param_4);
    if (param_4 < -param_2) {
      local_b8 = 0;
      kVar8 = _vm_read_overwrite(*(vm_map_t *)PTR__mach_task_self__001681c8,param_2,param_4,
                                 (vm_address_t)pvVar13,&local_b8);
      lVar14 = (*(code *)PTR___tlv_bootstrap_0016f5f0)(kVar8 == 0);
      lVar11 = 0x10;
      uVar10 = param_4;
      if ((extraout_w8 & extraout_w9) == 0) {
        lVar11 = 0x18;
        uVar10 = 1;
      }
      *(ulong *)(lVar14 + lVar11) = uVar10 + *(long *)(lVar14 + lVar11);
      if ((extraout_w8 & extraout_w9 & 1) == 0) goto LAB_00041f14;
      local_70 = 1;
      puVar24 = *(ulong **)(param_1 + 0x48);
      if (puVar24 < *(ulong **)(param_1 + 0x50)) {
        puVar24[1] = uStack_a8;
        *puVar24 = local_b0;
        puVar24[4] = 0;
        puVar24[5] = 0;
        puVar24[2] = 0;
        puVar24[3] = 0;
        puVar24[3] = (ulong)pvStack_98;
        puVar24[2] = (ulong)local_a0;
        puVar24[4] = (ulong)local_90;
        local_a0 = (void *)0x0;
        pvStack_98 = (void *)0x0;
        local_90 = (void *)0x0;
        puVar24[6] = 0;
        puVar24[7] = 0;
        puVar24[6] = (ulong)local_80;
        puVar24[5] = (ulong)pvStack_88;
        puVar24[7] = (ulong)local_78;
        pvStack_88 = (void *)0x0;
        local_80 = (void *)0x0;
        local_78 = (void *)0x0;
        *(undefined1 *)(puVar24 + 8) = 1;
        puVar24 = puVar24 + 9;
        *(ulong **)(param_1 + 0x48) = puVar24;
      }
      else {
        FUN_00047478(param_1 + 0x40,&local_b0);
        puVar24 = *(ulong **)(param_1 + 0x48);
      }
      std::mutex::lock();
      puVar22 = DAT_0016f9d0;
      puVar5 = DAT_0016f9c0;
      uVar10 = puVar24[-7];
      uVar12 = puVar24[-6];
      if (DAT_0016f9c8 < DAT_0016f9d0) {
        *DAT_0016f9c8 = uVar10;
        DAT_0016f9c8[1] = uVar12;
        DAT_0016f9c8 = DAT_0016f9c8 + 2;
      }
      else {
        sVar25 = (long)DAT_0016f9c8 - (long)DAT_0016f9c0;
        uVar1 = ((long)sVar25 >> 4) + 1;
        if (uVar1 >> 0x3c != 0) goto LAB_00042354;
        uVar23 = (long)DAT_0016f9d0 - (long)DAT_0016f9c0;
        uVar3 = (long)uVar23 >> 3;
        if ((ulong)((long)uVar23 >> 3) <= uVar1) {
          uVar3 = uVar1;
        }
        if (0x7fffffffffffffef < uVar23) {
          uVar3 = 0xfffffffffffffff;
        }
        if (uVar3 >> 0x3c != 0) goto LAB_00042364;
        pvVar13 = operator_new(uVar3 << 4);
        puVar2 = (ulong *)((long)pvVar13 + sVar25);
        puVar22 = (ulong *)((long)pvVar13 + uVar3 * 0x10);
        *puVar2 = uVar10;
        puVar2[1] = uVar12;
        puVar26 = puVar2 + ((long)sVar25 >> 4) * -2;
        _memmove(puVar26,puVar5,sVar25);
        DAT_0016f9c0 = puVar26;
        DAT_0016f9c8 = puVar2 + 2;
        DAT_0016f9d0 = puVar22;
        if (puVar5 != (ulong *)0x0) {
          operator_delete(puVar5,uVar23);
          puVar22 = DAT_0016f9d0;
        }
      }
      puVar5 = DAT_0016f9c0;
      uVar10 = puVar24[-4];
      uVar12 = puVar24[-3];
      if (DAT_0016f9c8 < puVar22) {
        *DAT_0016f9c8 = uVar10;
        DAT_0016f9c8[1] = uVar12;
        DAT_0016f9c8 = DAT_0016f9c8 + 2;
      }
      else {
        sVar25 = (long)DAT_0016f9c8 - (long)DAT_0016f9c0;
        uVar1 = ((long)sVar25 >> 4) + 1;
        if (uVar1 >> 0x3c != 0) {
LAB_00042354:
          FUN_0004444c(&DAT_0016f9c0);
                    /* WARNING: Does not return */
          pcVar6 = (code *)SoftwareBreakpoint(1,0x4236c);
          (*pcVar6)();
        }
        uVar23 = (long)puVar22 - (long)DAT_0016f9c0;
        uVar3 = (long)uVar23 >> 3;
        if ((ulong)((long)uVar23 >> 3) <= uVar1) {
          uVar3 = uVar1;
        }
        if (0x7fffffffffffffef < uVar23) {
          uVar3 = 0xfffffffffffffff;
        }
        if (uVar3 >> 0x3c != 0) {
LAB_00042364:
                    /* WARNING: Subroutine does not return */
          FUN_00044264();
        }
        pvVar13 = operator_new(uVar3 << 4);
        puVar22 = (ulong *)((long)pvVar13 + sVar25);
        puVar2 = (ulong *)((long)pvVar13 + uVar3 * 0x10);
        *puVar22 = uVar10;
        puVar22[1] = uVar12;
        puVar26 = puVar22 + ((long)sVar25 >> 4) * -2;
        _memmove(puVar26,puVar5,sVar25);
        DAT_0016f9c0 = puVar26;
        DAT_0016f9c8 = puVar22 + 2;
        DAT_0016f9d0 = puVar2;
        if (puVar5 != (ulong *)0x0) {
          operator_delete(puVar5,uVar23);
        }
      }
      puVar16 = &DAT_0016f9e0;
      std::mutex::unlock();
      puVar15 = DAT_0016f9e0;
      while (puVar19 = puVar16, puVar15 != (undefined8 *)0x0) {
        while (puVar16 = puVar15, (ulong)puVar16[4] <= param_2) {
          if (param_2 <= (ulong)puVar16[4]) goto LAB_00042180;
          puVar15 = (undefined8 *)puVar16[1];
          if ((undefined8 *)puVar16[1] == (undefined8 *)0x0) {
            puVar19 = puVar16 + 1;
            goto LAB_00042130;
          }
        }
        puVar15 = (undefined8 *)*puVar16;
      }
LAB_00042130:
      puVar15 = operator_new(0x38);
      puVar15[5] = 0;
      puVar15[6] = 0;
      puVar15[4] = param_2;
      *puVar15 = 0;
      puVar15[1] = 0;
      puVar15[2] = puVar16;
      *puVar19 = puVar15;
      if ((undefined8 *)*DAT_0016f9d8 != (undefined8 *)0x0) {
        DAT_0016f9d8 = (undefined8 *)*DAT_0016f9d8;
      }
      FUN_00047668(DAT_0016f9e0,puVar15);
      DAT_0016f9e8 = DAT_0016f9e8 + 1;
      puVar16 = puVar15;
LAB_00042180:
      puVar16[5] = param_2 + param_4;
      puVar16[6] = param_1;
      *(undefined1 *)(param_1 + 0x58) = 1;
      iVar9 = FUN_0003ecd0(param_2,param_3,param_4);
      puVar4 = PTR__mach_task_self__001681c8;
      data = operator_new(param_4);
      _bzero(data,param_4);
      local_b8 = 0;
      kVar8 = _vm_read_overwrite(*(vm_map_t *)puVar4,param_2,param_4,(vm_address_t)data,&local_b8);
      lVar11 = 0x10;
      uVar10 = param_4;
      if (kVar8 != 0 || local_b8 != param_4) {
        lVar11 = 0x18;
        uVar10 = 1;
      }
      *(ulong *)(lVar14 + lVar11) = uVar10 + *(long *)(lVar14 + lVar11);
      if (kVar8 != 0 || local_b8 != param_4) {
LAB_000422e0:
        uVar10 = 0;
      }
      else {
        pcVar17 = (char *)puVar24[-7];
        pcVar21 = data;
        uVar10 = param_4;
        if (param_4 == puVar24[-6] - (long)pcVar17) {
          for (; uVar10 != 0; uVar10 = uVar10 - 1) {
            if (*pcVar21 != *pcVar17) goto LAB_00042298;
            pcVar17 = pcVar17 + 1;
            pcVar21 = pcVar21 + 1;
          }
          FUN_000423d8(&DAT_0016f9d8,&local_c0);
          lVar14 = *(long *)(param_1 + 0x48);
          *(undefined1 *)(lVar14 + -8) = 0;
          lVar11 = *(long *)(param_1 + 0x40);
          if (lVar11 == lVar14) {
            bVar18 = 0;
          }
          else {
            do {
              lVar20 = lVar11 + 0x48;
              bVar18 = *(byte *)(lVar11 + 0x40);
              if ((bVar18 & 1) != 0) break;
              lVar11 = lVar20;
            } while (lVar20 != lVar14);
          }
          *(byte *)(param_1 + 0x58) = bVar18;
        }
LAB_00042298:
        if ((iVar9 == 0) || (pcVar17 = (char *)puVar24[-4], param_4 != puVar24[-3] - (long)pcVar17))
        goto LAB_000422e0;
        pcVar21 = data;
        uVar12 = param_4;
        if (param_4 == 0) {
          uVar10 = 1;
        }
        else {
          do {
            uVar12 = uVar12 - 1;
            uVar10 = (ulong)(*pcVar21 == *pcVar17);
            if (*pcVar21 != *pcVar17) break;
            pcVar17 = pcVar17 + 1;
            pcVar21 = pcVar21 + 1;
          } while (uVar12 != 0);
        }
      }
      operator_delete(data,param_4);
    }
    else {
LAB_00041f14:
      uVar10 = 0;
    }
    if (pvStack_88 != (void *)0x0) {
      local_80 = pvStack_88;
      operator_delete(pvStack_88,(long)local_78 - (long)pvStack_88);
    }
    if (local_a0 != (void *)0x0) {
      pvStack_98 = local_a0;
      operator_delete(local_a0,(long)local_90 - (long)local_a0);
    }
  }
  else {
    puVar16 = &DAT_0016f9e0;
    puVar15 = puVar16;
    puVar19 = DAT_0016f9e0;
    do {
      lVar11 = 8;
      if (param_2 <= (ulong)puVar19[4]) {
        lVar11 = 0;
        puVar15 = puVar19;
      }
      puVar19 = *(undefined8 **)((long)puVar19 + lVar11);
    } while (puVar19 != (undefined8 *)0x0);
    if (((undefined8 **)puVar15 == &DAT_0016f9e0) ||
       (puVar16 = puVar15, param_2 + param_4 <= (ulong)puVar15[4])) goto LAB_00041d7c;
LAB_00041dc4:
    uVar10 = 0;
  }
  std::mutex::unlock();
  std::mutex::unlock();
LAB_00041cd0:
  if (*(long *)PTR____stack_chk_guard_00168028 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail(uVar10);
  }
  return;
}

