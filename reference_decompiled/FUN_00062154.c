
void FUN_00062154(long param_1,undefined8 param_2)

{
  char *pcVar1;
  undefined8 *****pppppuVar2;
  uint uVar3;
  undefined *puVar4;
  kern_return_t kVar5;
  int iVar6;
  long lVar7;
  undefined8 uVar8;
  undefined8 *puVar9;
  long *plVar10;
  int *piVar11;
  long lVar12;
  int *piVar13;
  bool bVar14;
  ulong uVar15;
  char *address;
  code *pcVar16;
  vm_address_t vVar17;
  code *pcVar18;
  char *local_b8;
  undefined8 local_b0;
  ulong uStack_a8;
  undefined1 *local_a0;
  long lStack_98;
  ulong local_90;
  undefined8 ****local_80;
  long lStack_78;
  ulong local_70;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_00168028;
  DAT_0016c5c0 = 0;
  DAT_0016c5d0 = 0;
  DAT_0016c5c8 = 0;
  DAT_0016c5e0 = 0;
  DAT_0016c5d8 = 0;
  DAT_0016c5f0 = 0;
  DAT_0016c5e8 = 0;
  DAT_0016c600 = 0;
  DAT_0016c5f8 = 0;
  lVar7 = __dyld_get_image_vmaddr_slide(0);
  puVar4 = PTR__mach_task_self__001681c8;
  local_80 = (undefined8 ****)0x0;
  lStack_78 = 0;
  pcVar16 = (code *)(lVar7 + 0x101c520e0);
  if (pcVar16 == (code *)0x0) {
    pcVar18 = (code *)0x0;
    address = section_00000068.segname + 0xc;
LAB_00062260:
    lStack_78 = 0;
    local_80 = (undefined8 *****)0x0;
    local_a0 = (undefined1 *)0x0;
    kVar5 = _vm_read_overwrite(*(vm_map_t *)puVar4,(vm_address_t)address,0x10,
                               (vm_address_t)&local_80,(vm_size_t *)&local_a0);
    if (kVar5 == 0 && (dword *)local_a0 == &MACH_HEADER.ncmds) {
      uVar8 = 0;
      pcVar1 = (char *)0x0;
      if ((undefined8 *****)local_80 == (undefined8 *****)0xa9014ff4d100c3ff &&
          lStack_78 == -0x6eff7c0256fd8403) {
        pcVar1 = address;
      }
      if ((pcVar18 == (code *)0x0) ||
         ((undefined8 *****)local_80 != (undefined8 *****)0xa9014ff4d100c3ff ||
          lStack_78 != -0x6eff7c0256fd8403)) goto LAB_00062290;
      local_b8 = operator_new(0x20);
      uStack_a8 = 0x8000000000000020;
      local_b0 = 0x17;
      builtin_strncpy(local_b8,"_RAA_ESP_OFFSET_MODE = ",0x18);
      puVar9 = (undefined8 *)std::string::append((char *)&local_b8);
      lStack_98 = puVar9[1];
      local_a0 = (undefined1 *)*puVar9;
      local_90 = puVar9[2];
      puVar9[1] = 0;
      puVar9[2] = 0;
      *puVar9 = 0;
      plVar10 = (long *)std::string::append((char *)&local_a0);
      lStack_78 = plVar10[1];
      local_80 = (undefined8 ****)*plVar10;
      local_70 = plVar10[2];
      plVar10[1] = 0;
      plVar10[2] = 0;
      *plVar10 = 0;
      if ((long)local_90 < 0) {
        operator_delete(local_a0,local_90 & 0x7fffffffffffffff);
      }
      if ((long)uStack_a8 < 0) {
        operator_delete(local_b8,uStack_a8 & 0x7fffffffffffffff);
      }
      pppppuVar2 = (undefined8 *****)local_80;
      if (-1 < (long)local_70) {
        pppppuVar2 = &local_80;
      }
      plVar10 = (long *)(**(code **)(param_1 + 0x28))(pppppuVar2,0x101,param_2,param_2,0);
      uVar8 = 0;
      if (plVar10 != (long *)0x0) {
        lVar12 = *plVar10;
        *plVar10 = lVar12 + -1;
        if (lVar12 + -1 == 0) {
          (**(code **)(plVar10[1] + 0x30))();
        }
        DAT_0016c5d8 = (*pcVar18)(param_2,"_RAA_ESP_NATIVE_NONE");
        piVar11 = (int *)__dyld_get_image_header(0);
        uVar8 = 0;
        if (piVar11 != (int *)0x0) {
          if ((((*piVar11 == -0x1120531) && (piVar11[1] == 0x100000c)) && (piVar11[3] == 2)) &&
             (iVar6 = piVar11[4], iVar6 != 0)) {
            bVar14 = false;
            piVar13 = piVar11 + 8;
            do {
              uVar15 = (long)(piVar11 + 8) + ((ulong)(uint)piVar11[5] - (long)piVar13);
              if ((long)uVar15 < 8) goto LAB_00062880;
              uVar3 = piVar13[1];
              if (uVar3 < 8 || uVar15 < uVar3) goto LAB_00062880;
              if (0x17 < uVar3 && *piVar13 == 0x1b) {
                bVar14 = *(long *)(piVar13 + 2) == 0x59317c7611781743 &&
                         *(long *)(piVar13 + 4) == -0x67ec5eec3f11ff7e;
              }
              piVar13 = (int *)((long)piVar13 + (ulong)uVar3);
              iVar6 = iVar6 + -1;
            } while (iVar6 != 0);
            if (bVar14) {
              uVar8 = FUN_00061db8(lVar7);
              if ((int)uVar8 == 0) goto LAB_00062884;
              local_a0 = (undefined1 *)0x0;
              lStack_98 = 0;
              vVar17 = lVar7 + 0x101c8f328;
              if (vVar17 == 0) {
                DAT_0016c5f8 = 0;
                vVar17 = 0x3a4;
LAB_000625cc:
                lStack_98 = 0;
                local_a0 = (undefined1 *)0x0;
                local_b8 = (char *)0x0;
                kVar5 = _vm_read_overwrite(*(vm_map_t *)puVar4,vVar17,0x10,(vm_address_t)&local_a0,
                                           (vm_size_t *)&local_b8);
                DAT_0016c600 = 0;
                if (((kVar5 == 0) && (local_b8 == "\x1b")) &&
                   (DAT_0016c600 = 0,
                   local_a0 == (undefined1 *)0x910003fda9bf7bfd && lStack_98 == 0x3942ad08f9400408))
                {
                  DAT_0016c600 = vVar17;
                }
                pcVar16 = (code *)(lVar7 + 0x101c78cd4);
                if (pcVar16 != (code *)0x0) goto LAB_00062644;
                pcVar18 = (code *)0x0;
                vVar17 = 0xfffffffffef00a30;
LAB_000626d8:
                lStack_98 = 0;
                local_a0 = (undefined1 *)0x0;
                local_b8 = (char *)0x0;
                kVar5 = _vm_read_overwrite(*(vm_map_t *)puVar4,vVar17,0x10,(vm_address_t)&local_a0,
                                           (vm_size_t *)&local_b8);
                DAT_0016c5e0 = 0;
                if (((kVar5 == 0) && ((dword *)local_b8 == &MACH_HEADER.ncmds)) &&
                   (DAT_0016c5e0 = 0,
                   local_a0 == (undefined1 *)0x910003fda9bf7bfd && lStack_98 == -0x4bffff9706bfebf8)
                   ) {
                  DAT_0016c5e0 = vVar17;
                }
                local_a0 = (undefined1 *)0x0;
                lStack_98 = 0;
                vVar17 = lVar7 + 0x100b87a84;
                if (vVar17 != 0) goto LAB_00062750;
                DAT_0016c5e8 = 0;
              }
              else {
                local_b8 = (char *)0x0;
                kVar5 = _vm_read_overwrite(*(vm_map_t *)puVar4,vVar17,0x10,(vm_address_t)&local_a0,
                                           (vm_size_t *)&local_b8);
                DAT_0016c5f8 = 0;
                if (((kVar5 == 0) && (local_b8 == "\x1b")) &&
                   (DAT_0016c5f8 = 0,
                   local_a0 == (undefined1 *)0xa9014ff4a9bd57f6 && lStack_98 == -0x6eff7c0256fd8403)
                   ) {
                  DAT_0016c5f8 = vVar17;
                }
                vVar17 = lVar7 + 0x101c8f6cc;
                if (vVar17 != 0) goto LAB_000625cc;
                DAT_0016c600 = 0;
                pcVar16 = (code *)&SUB_fffffffffffe9608;
LAB_00062644:
                lStack_98 = 0;
                local_a0 = (undefined1 *)0x0;
                local_b8 = (char *)0x0;
                kVar5 = _vm_read_overwrite(*(vm_map_t *)puVar4,(vm_address_t)pcVar16,0x10,
                                           (vm_address_t)&local_a0,(vm_size_t *)&local_b8);
                pcVar18 = (code *)0x0;
                if (((kVar5 == 0) && (local_b8 == "\x1b")) &&
                   (pcVar18 = (code *)0x0,
                   local_a0 == (undefined1 *)0xa9014ff4a9bd57f6 && lStack_98 == -0x6eff7c0256fd8403)
                   ) {
                  pcVar18 = pcVar16;
                }
                vVar17 = lVar7 + 0x100b79704;
                if (vVar17 != 0) goto LAB_000626d8;
                DAT_0016c5e0 = 0;
                vVar17 = 0xe380;
LAB_00062750:
                lStack_98 = 0;
                local_a0 = (undefined1 *)0x0;
                local_b8 = (char *)0x0;
                kVar5 = _vm_read_overwrite(*(vm_map_t *)puVar4,vVar17,0x10,(vm_address_t)&local_a0,
                                           (vm_size_t *)&local_b8);
                DAT_0016c5e8 = 0;
                if (((kVar5 == 0) && ((dword *)local_b8 == &MACH_HEADER.ncmds)) &&
                   (DAT_0016c5e8 = 0,
                   local_a0 == (undefined1 *)0x910003fda9bf7bfd && lStack_98 == -0x4bffff9706bfe7f8)
                   ) {
                  DAT_0016c5e8 = vVar17;
                }
              }
              DAT_0016c5c8 = FUN_00061fa0(&PTR_s_world_camera_00169338,lVar7);
              DAT_0016c5d0 = FUN_00061fa0(&PTR_s_world_model_00169350,lVar7);
              if ((((((((DAT_0016c5d0 != 0 && DAT_0016c5c8 != 0) && DAT_0016c5e8 != 0) &&
                      DAT_0016c5e0 != 0) && DAT_0016c600 != 0) && DAT_0016c5f8 != 0) &&
                   DAT_0016c5d8 != 0) && pcVar18 != (code *)0x0) &&
                 (plVar10 = (long *)(*pcVar18)(&PTR_s__esp_offset_project_0016c608,0,0),
                 plVar10 != (long *)0x0)) {
                iVar6 = (*(code *)pcVar1)(param_2,"_RAA_ESP_OFFSET_PROJECT",plVar10);
                lVar12 = *plVar10;
                *plVar10 = lVar12 + -1;
                if (lVar12 + -1 == 0) {
                  (**(code **)(plVar10[1] + 0x30))(plVar10);
                }
                if ((iVar6 == 0) &&
                   (plVar10 = (long *)(*pcVar18)(&PTR_s__esp_offset_bone_0016c628,0,0),
                   plVar10 != (long *)0x0)) {
                  iVar6 = (*(code *)pcVar1)(param_2,"_RAA_ESP_OFFSET_BONE",plVar10);
                  lVar12 = *plVar10;
                  *plVar10 = lVar12 + -1;
                  if (lVar12 + -1 == 0) {
                    (**(code **)(plVar10[1] + 0x30))(plVar10);
                  }
                  if (iVar6 == 0) {
                    DAT_0016c5c0 = 1;
                    plVar10 = (long *)(**(code **)(param_1 + 0x28))
                                                ("_RAA_ESP_OFFSETS_READY = True\n",0x101,param_2,
                                                 param_2,0);
                    if (plVar10 == (long *)0x0) {
                      DAT_0016c5c0 = 0;
                      uVar8 = 0;
                    }
                    else {
                      lVar12 = *plVar10;
                      *plVar10 = lVar12 + -1;
                      if (lVar12 + -1 == 0) {
                        (**(code **)(plVar10[1] + 0x30))();
                      }
                      lVar12 = FUN_00062ad8(&DAT_000bb020,lVar7);
                      if (lVar12 != 0) {
                        DAT_0016c5f0 = FUN_00062ad8(&DAT_000bb038,lVar7);
                      }
                      if (DAT_0016c5f0 != 0) {
                        plVar10 = (long *)(*pcVar18)(&PTR_s__native_model_xray_0016c648,0,0);
                        if (plVar10 == (long *)0x0) {
                          (**(code **)(param_1 + 0x30))();
                        }
                        else {
                          iVar6 = (*(code *)pcVar1)(param_2,"_RAA_ESP_XRAY_SHOW",plVar10);
                          lVar7 = *plVar10;
                          *plVar10 = lVar7 + -1;
                          if (lVar7 + -1 == 0) {
                            (**(code **)(plVar10[1] + 0x30))(plVar10);
                          }
                          if (iVar6 == 0) {
                            plVar10 = (long *)(**(code **)(param_1 + 0x28))
                                                        ("_RAA_ESP_XRAY_READY = True\n",0x101,
                                                         param_2,param_2,0);
                            if (plVar10 == (long *)0x0) {
                              (**(code **)(param_1 + 0x30))();
                            }
                            else {
                              lVar7 = *plVar10;
                              *plVar10 = lVar7 + -1;
                              if (lVar7 + -1 == 0) {
                                (**(code **)(plVar10[1] + 0x30))();
                              }
                            }
                          }
                          else {
                            (**(code **)(param_1 + 0x30))();
                          }
                        }
                      }
                      uVar8 = 1;
                    }
                    goto LAB_00062884;
                  }
                }
              }
            }
          }
LAB_00062880:
          uVar8 = 0;
        }
      }
LAB_00062884:
      if ((long)local_70 < 0) {
        operator_delete(local_80,local_70 & 0x7fffffffffffffff);
      }
      goto LAB_00062290;
    }
  }
  else {
    local_a0 = (undefined1 *)0x0;
    kVar5 = _vm_read_overwrite(*(vm_map_t *)PTR__mach_task_self__001681c8,(vm_address_t)pcVar16,0x10
                               ,(vm_address_t)&local_80,(vm_size_t *)&local_a0);
    pcVar18 = (code *)0x0;
    if ((kVar5 == 0 && (dword *)local_a0 == &MACH_HEADER.ncmds) &&
       (pcVar18 = (code *)0x0,
       local_80 == (undefined8 ****)0xa9017bfda9be4ff4 && lStack_78 == -0x55fffc0c6effbc03)) {
      pcVar18 = pcVar16;
    }
    local_80 = (undefined8 *****)0x0;
    lStack_78 = 0;
    address = (char *)(lVar7 + 0x101c52164);
    if (address != (char *)0x0) goto LAB_00062260;
  }
  uVar8 = 0;
LAB_00062290:
  if (*(long *)PTR____stack_chk_guard_00168028 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail(uVar8);
  }
  return;
}

