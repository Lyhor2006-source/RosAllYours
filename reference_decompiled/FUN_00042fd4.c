
undefined8 FUN_00042fd4(long param_1,long param_2)

{
  long lVar1;
  undefined8 *puVar2;
  code *pcVar3;
  bool bVar4;
  int iVar5;
  kern_return_t kVar6;
  long lVar7;
  ulong uVar8;
  ulong uVar9;
  char *data;
  long *plVar10;
  undefined8 *puVar11;
  vm_address_t vVar12;
  undefined8 *puVar13;
  char *pcVar14;
  vm_address_t *extraout_x9;
  char *pcVar15;
  undefined8 *puVar16;
  char *pcVar17;
  undefined8 *puVar18;
  vm_address_t vVar19;
  vm_address_t *pvVar20;
  undefined8 uVar21;
  undefined8 uVar22;
  char *pcVar23;
  char *local_88;
  undefined8 uStack_80;
  char *local_78;
  vm_size_t local_70;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_00168028;
  iVar5 = FUN_0003eefc(2);
  if ((((iVar5 != 0) && (iVar5 = FUN_00070314(), iVar5 != 0)) &&
      (lVar7 = FUN_0007011c(), lVar7 != 0)) && (lVar7 = FUN_00070754(), lVar7 != 0)) {
    FUN_000716a0();
    iVar5 = FUN_00073ff4();
    if (iVar5 != 0) {
      FUN_000716a0();
      uVar8 = FUN_0007c660();
      if ((uVar8 >> 0x20 != 0) && (uVar9 = FUN_0007011c(), uVar8 != uVar9)) {
        std::mutex::lock();
        std::mutex::lock();
        pvVar20 = *(vm_address_t **)(param_1 + 0x40);
        if (pvVar20 == *(vm_address_t **)(param_1 + 0x48)) {
          uVar21 = 1;
        }
        else {
          lVar7 = (*(code *)PTR___tlv_bootstrap_0016f5f0)();
          uVar22 = 1;
          do {
            uVar21 = uVar22;
            if ((pvVar20[8] & 1) == 0) {
              uVar8 = pvVar20[1];
              local_88 = (char *)0x0;
              uStack_80 = 0;
              local_78 = (char *)0x0;
              if (uVar8 == 0) {
                pcVar23 = (char *)0x0;
                data = (char *)0x0;
              }
              else {
                if ((long)uVar8 < 0) {
                    /* WARNING: Subroutine does not return */
                  FUN_00047464(&local_88);
                }
                data = operator_new(uVar8);
                pcVar23 = data + uVar8;
                local_88 = data;
                local_78 = pcVar23;
                _bzero(data,uVar8);
              }
              local_70 = *pvVar20;
              plVar10 = *(long **)(param_2 + 0x18);
              if (plVar10 == (long *)0x0) {
                FUN_000443fc();
                    /* WARNING: Does not return */
                pcVar3 = (code *)SoftwareBreakpoint(1,0x43494);
                (*pcVar3)();
              }
              iVar5 = (**(code **)(*plVar10 + 0x30))(plVar10,&local_70);
              uVar21 = 0;
              if (iVar5 == 0) {
LAB_000430e8:
                if (data == (char *)0x0) goto LAB_00043100;
              }
              else {
                vVar12 = *pvVar20;
                if (((vVar12 == 0) || (data == (char *)0x0)) ||
                   ((pcVar23 == data || (CARRY8((long)pcVar23 - (long)data,vVar12)))))
                goto LAB_000430e8;
                local_70 = 0;
                kVar6 = _vm_read_overwrite(*(vm_map_t *)PTR__mach_task_self__001681c8,vVar12,
                                           (long)pcVar23 - (long)data,(vm_address_t)data,&local_70);
                vVar19 = (long)pcVar23 - (long)data;
                lVar1 = 0x10;
                vVar12 = vVar19;
                if (kVar6 != 0 || local_70 != vVar19) {
                  lVar1 = 0x18;
                  vVar12 = 1;
                }
                *(vm_address_t *)(lVar7 + lVar1) = vVar12 + *(long *)(lVar7 + lVar1);
                puVar13 = DAT_0016f9e0;
                puVar2 = DAT_0016f9d8;
                if ((kVar6 == 0 && local_70 == vVar19) &&
                   (pcVar14 = (char *)pvVar20[2], pcVar17 = data,
                   vVar19 == pvVar20[3] - (long)pcVar14)) {
                  do {
                    pcVar15 = pcVar17 + 1;
                    if (*pcVar17 != *pcVar14) goto LAB_000430e4;
                    pcVar14 = pcVar14 + 1;
                    pcVar17 = pcVar15;
                  } while (pcVar15 != pcVar23);
                  if (DAT_0016f9e0 == (undefined8 *)0x0) {
                    puVar18 = &DAT_0016f9e0;
LAB_0004329c:
                    if (puVar18 == DAT_0016f9d8) {
                      uVar8 = *pvVar20;
                    }
                    else {
                      puVar16 = (undefined8 *)*puVar18;
                      if ((undefined8 *)*puVar18 == (undefined8 *)0x0) {
                        do {
                          puVar11 = (undefined8 *)puVar18[2];
                          bVar4 = puVar18 == (undefined8 *)*puVar11;
                          puVar18 = puVar11;
                        } while (bVar4);
                      }
                      else {
                        do {
                          puVar11 = puVar16;
                          puVar16 = (undefined8 *)puVar11[1];
                        } while ((undefined8 *)puVar11[1] != (undefined8 *)0x0);
                      }
                      uVar8 = *pvVar20;
                      if (uVar8 < (ulong)puVar11[5]) goto LAB_000430e4;
                    }
                    *(undefined1 *)(pvVar20 + 8) = 1;
                    *(undefined1 *)(param_1 + 0x58) = 1;
                    vVar12 = pvVar20[1];
                    puVar18 = &DAT_0016f9e0;
                    while (puVar16 = puVar18, puVar13 != (undefined8 *)0x0) {
                      while (puVar11 = puVar13, puVar18 = puVar11, (ulong)puVar11[4] <= uVar8) {
                        if (uVar8 <= (ulong)puVar11[4]) goto LAB_0004339c;
                        puVar13 = (undefined8 *)puVar11[1];
                        if ((undefined8 *)puVar11[1] == (undefined8 *)0x0) {
                          puVar16 = puVar11 + 1;
                          goto LAB_00043340;
                        }
                      }
                      puVar13 = (undefined8 *)*puVar11;
                    }
LAB_00043340:
                    puVar11 = operator_new(0x38);
                    puVar11[5] = 0;
                    puVar11[6] = 0;
                    puVar11[4] = uVar8;
                    *puVar11 = 0;
                    puVar11[1] = 0;
                    puVar11[2] = puVar18;
                    *puVar16 = puVar11;
                    if ((undefined8 *)*puVar2 != (undefined8 *)0x0) {
                      DAT_0016f9d8 = (undefined8 *)*puVar2;
                    }
                    FUN_00047668(DAT_0016f9e0,puVar11);
                    DAT_0016f9e8 = DAT_0016f9e8 + 1;
LAB_0004339c:
                    puVar11[5] = vVar12 + uVar8;
                    puVar11[6] = param_1;
                    iVar5 = FUN_0003ecd0(*pvVar20,pvVar20[5],pvVar20[1]);
                    uVar8 = (long)pcVar23 - (long)data;
                    if ((iVar5 != 0) && (uVar8 < -*pvVar20)) {
                      local_70 = 0;
                      kVar6 = _vm_read_overwrite(*(vm_map_t *)PTR__mach_task_self__001681c8,*pvVar20
                                                 ,(long)pcVar23 - (long)data,(vm_address_t)data,
                                                 &local_70);
                      lVar1 = 0x10;
                      uVar9 = uVar8;
                      if (kVar6 != 0 || local_70 != uVar8) {
                        lVar1 = 0x18;
                        uVar9 = 1;
                      }
                      *(ulong *)(lVar7 + lVar1) = uVar9 + *(long *)(lVar7 + lVar1);
                      if ((kVar6 == 0 && local_70 == uVar8) &&
                         (pcVar14 = (char *)pvVar20[5], pcVar17 = data,
                         uVar8 == pvVar20[6] - (long)pcVar14)) {
                        do {
                          pcVar15 = pcVar17 + 1;
                          if (*pcVar17 != *pcVar14) goto LAB_000430e4;
                          pcVar14 = pcVar14 + 1;
                          pcVar17 = pcVar15;
                          uVar21 = uVar22;
                        } while (pcVar15 != pcVar23);
                        goto LAB_000430e8;
                      }
                    }
                  }
                  else {
                    puVar16 = &DAT_0016f9e0;
                    puVar18 = DAT_0016f9e0;
                    do {
                      lVar1 = 8;
                      if (*pvVar20 <= (ulong)puVar18[4]) {
                        lVar1 = 0;
                        puVar16 = puVar18;
                      }
                      puVar18 = *(undefined8 **)((long)puVar18 + lVar1);
                    } while (puVar18 != (undefined8 *)0x0);
                    puVar18 = &DAT_0016f9e0;
                    if (((undefined8 **)puVar16 == &DAT_0016f9e0) ||
                       (puVar18 = puVar16, pvVar20[1] + *pvVar20 <= (ulong)puVar16[4]))
                    goto LAB_0004329c;
                  }
LAB_000430e4:
                  uVar21 = 0;
                  goto LAB_000430e8;
                }
                uVar21 = 0;
              }
              operator_delete(data,(long)pcVar23 - (long)data);
            }
LAB_00043100:
            pvVar20 = pvVar20 + 9;
            uVar22 = uVar21;
          } while (pvVar20 != extraout_x9);
        }
        std::mutex::unlock();
        std::mutex::unlock();
        goto LAB_00043060;
      }
    }
  }
  uVar21 = 0;
LAB_00043060:
  if (*(long *)PTR____stack_chk_guard_00168028 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return uVar21;
}

