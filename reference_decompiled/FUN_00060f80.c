
void FUN_00060f80(vm_address_t *param_1,char *param_2)

{
  uint uVar1;
  undefined *puVar2;
  kern_return_t kVar3;
  int *piVar4;
  vm_address_t vVar5;
  undefined8 uVar6;
  long lVar7;
  int iVar8;
  undefined *puVar9;
  vm_address_t vVar10;
  int *piVar11;
  bool bVar12;
  ulong uVar13;
  undefined *address;
  vm_size_t local_70;
  long local_68;
  long lStack_60;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_00168028;
  piVar4 = (int *)__dyld_get_image_header(0);
  if ((((piVar4 != (int *)0x0) && (*piVar4 == -0x1120531)) && (piVar4[1] == 0x100000c)) &&
     ((piVar4[3] == 2 && (iVar8 = piVar4[4], iVar8 != 0)))) {
    bVar12 = false;
    piVar11 = piVar4 + 8;
    do {
      uVar13 = (long)(piVar4 + 8) + ((ulong)(uint)piVar4[5] - (long)piVar11);
      if ((long)uVar13 < 8) goto LAB_000612b4;
      uVar1 = piVar11[1];
      if (uVar1 < 8 || uVar13 < uVar1) goto LAB_000612b4;
      if (0x17 < uVar1 && *piVar11 == 0x1b) {
        bVar12 = *(long *)(piVar11 + 2) == 0x59317c7611781743 &&
                 *(long *)(piVar11 + 4) == -0x67ec5eec3f11ff7e;
      }
      piVar11 = (int *)((long)piVar11 + (ulong)uVar1);
      iVar8 = iVar8 + -1;
    } while (iVar8 != 0);
    if (bVar12) {
      vVar5 = _dlsym(0xfffffffffffffffe,"Py_IsInitialized");
      *param_1 = vVar5;
      vVar5 = _dlsym(0xfffffffffffffffe,"PyGILState_Ensure");
      param_1[1] = vVar5;
      vVar5 = _dlsym(0xfffffffffffffffe,"PyGILState_Release");
      param_1[2] = vVar5;
      vVar5 = _dlsym(0xfffffffffffffffe,"PyImport_AddModule");
      param_1[3] = vVar5;
      vVar5 = _dlsym(0xfffffffffffffffe,"PyModule_GetDict");
      param_1[4] = vVar5;
      vVar5 = _dlsym(0xfffffffffffffffe,"PyRun_StringFlags");
      param_1[5] = vVar5;
      vVar5 = _dlsym(0xfffffffffffffffe,"PyErr_Clear");
      param_1[6] = vVar5;
      if ((((*param_1 != 0) && (param_1[1] != 0)) &&
          ((param_1[2] != 0 && (((param_1[3] != 0 && (param_1[4] != 0)) && (param_1[5] != 0)))))) &&
         (vVar5 != 0)) {
LAB_00061140:
        uVar6 = 1;
        goto LAB_000612c0;
      }
      piVar4 = (int *)__dyld_get_image_header(0);
      if (((piVar4 != (int *)0x0) && (*piVar4 == -0x1120531)) &&
         ((piVar4[1] == 0x100000c && ((piVar4[3] == 2 && (iVar8 = piVar4[4], iVar8 != 0)))))) {
        bVar12 = false;
        piVar11 = piVar4 + 8;
        do {
          uVar13 = (long)(piVar4 + 8) + ((ulong)(uint)piVar4[5] - (long)piVar11);
          if ((long)uVar13 < 8) goto LAB_000612b4;
          uVar1 = piVar11[1];
          if (uVar1 < 8 || uVar13 < uVar1) goto LAB_000612b4;
          if (0x17 < uVar1 && *piVar11 == 0x1b) {
            bVar12 = *(long *)(piVar11 + 2) == 0x59317c7611781743 &&
                     *(long *)(piVar11 + 4) == -0x67ec5eec3f11ff7e;
          }
          piVar11 = (int *)((long)piVar11 + (ulong)uVar1);
          iVar8 = iVar8 + -1;
        } while (iVar8 != 0);
        if (bVar12) {
          lVar7 = __dyld_get_image_vmaddr_slide(0);
          puVar2 = PTR__mach_task_self__001681c8;
          local_68 = 0;
          lStack_60 = 0;
          vVar5 = lVar7 + 0x101d05a24;
          if (vVar5 == 0) {
            *param_1 = 0;
            vVar5 = 0xfffffffffffff734;
LAB_00061300:
            lStack_60 = 0;
            local_68 = 0;
            local_70 = 0;
            kVar3 = _vm_read_overwrite(*(vm_map_t *)puVar2,vVar5,0x10,(vm_address_t)&local_68,
                                       &local_70);
            vVar10 = 0;
            if ((kVar3 == 0 && local_70 == 0x10) &&
               (vVar10 = 0, local_68 == -0x56fe84025641b00c && lStack_60 == -0x6ffecc176effbc03)) {
              vVar10 = vVar5;
            }
            param_1[1] = vVar10;
            vVar5 = lVar7 + 0x101d051dc;
            if (vVar5 != 0) goto LAB_0006136c;
            param_1[2] = 0;
            vVar5 = 0xffffffffffff3df8;
LAB_00061410:
            lStack_60 = 0;
            local_68 = 0;
            local_70 = 0;
            kVar3 = _vm_read_overwrite(*(vm_map_t *)puVar2,vVar5,0x10,(vm_address_t)&local_68,
                                       &local_70);
            vVar10 = 0;
            if (((kVar3 == 0) && (local_70 == 0x10)) &&
               (vVar10 = 0, local_68 == -0x56feb00b5642a80a && lStack_60 == -0x6eff7c0256fd8403)) {
              vVar10 = vVar5;
            }
            param_1[3] = vVar10;
            vVar5 = lVar7 + 0x101c79884;
            if (vVar5 != 0) goto LAB_00061494;
            param_1[4] = 0;
            address = &DAT_0008d018;
LAB_0006152c:
            lStack_60 = 0;
            local_68 = 0;
            local_70 = 0;
            kVar3 = _vm_read_overwrite(*(vm_map_t *)puVar2,(vm_address_t)address,0x10,
                                       (vm_address_t)&local_68,&local_70);
            puVar9 = (undefined *)0x0;
            if (((kVar3 == 0) && (local_70 == 0x10)) &&
               (puVar9 = (undefined *)0x0,
               local_68 == -0x56fea8095643a008 && lStack_60 == -0x56fc840256fdb00c)) {
              puVar9 = address;
            }
            param_1[5] = (vm_address_t)puVar9;
            local_68 = 0;
            lStack_60 = 0;
            vVar5 = lVar7 + 0x101cf17f0;
            if (vVar5 != 0) goto LAB_000615b0;
            vVar10 = 0;
          }
          else {
            local_70 = 0;
            kVar3 = _vm_read_overwrite(*(vm_map_t *)PTR__mach_task_self__001681c8,vVar5,0x10,
                                       (vm_address_t)&local_68,&local_70);
            vVar10 = 0;
            if ((kVar3 == 0 && local_70 == 0x10) &&
               (vVar10 = 0, local_68 == 0x39674100900133e8 && lStack_60 == -0x2efdfc0029a0fc40)) {
              vVar10 = vVar5;
            }
            *param_1 = vVar10;
            vVar5 = lVar7 + 0x101d05158;
            if (vVar5 != 0) goto LAB_00061300;
            param_1[1] = 0;
            vVar5 = 0x84;
LAB_0006136c:
            lStack_60 = 0;
            local_68 = 0;
            local_70 = 0;
            kVar3 = _vm_read_overwrite(*(vm_map_t *)puVar2,vVar5,0x10,(vm_address_t)&local_68,
                                       &local_70);
            vVar10 = 0;
            if (((kVar3 == 0) && (local_70 == 0x10)) &&
               (vVar10 = 0, local_68 == -0x56feb00b5642a80a && lStack_60 == -0x6eff7c0256fd8403)) {
              vVar10 = vVar5;
            }
            param_1[2] = vVar10;
            vVar5 = lVar7 + 0x101cf8fd4;
            if (vVar5 != 0) goto LAB_00061410;
            param_1[3] = 0;
            vVar5 = 0xfffffffffff808b0;
LAB_00061494:
            lStack_60 = 0;
            local_68 = 0;
            local_70 = 0;
            kVar3 = _vm_read_overwrite(*(vm_map_t *)puVar2,vVar5,0x10,(vm_address_t)&local_68,
                                       &local_70);
            vVar10 = 0;
            if (((kVar3 == 0) && (local_70 == 0x10)) &&
               (vVar10 = 0, local_68 == -0x56fe84025641b00c && lStack_60 == -0x55fffc0c6effbc03)) {
              vVar10 = vVar5;
            }
            param_1[4] = vVar10;
            address = (undefined *)(lVar7 + 0x101d0689c);
            if (address != (undefined *)0x0) goto LAB_0006152c;
            param_1[5] = 0;
            vVar5 = 0xfffffffffffeaf54;
LAB_000615b0:
            lStack_60 = 0;
            local_68 = 0;
            local_70 = 0;
            kVar3 = _vm_read_overwrite(*(vm_map_t *)puVar2,vVar5,0x10,(vm_address_t)&local_68,
                                       &local_70);
            vVar10 = 0;
            if (((kVar3 == 0) && (local_70 == 0x10)) &&
               (vVar10 = 0, local_68 == -0x56fe84025641b00c && lStack_60 == -0x2ffec0f76effbc03)) {
              vVar10 = vVar5;
            }
          }
          param_1[6] = vVar10;
          if (((*param_1 != 0) && (param_1[1] != 0)) &&
             ((param_1[2] != 0 &&
              ((((param_1[3] != 0 && (param_1[4] != 0)) && (vVar10 != 0)) && (param_1[5] != 0))))))
          goto LAB_00061140;
        }
      }
    }
  }
LAB_000612b4:
  std::string::assign(param_2);
  uVar6 = 0;
LAB_000612c0:
  if (*(long *)PTR____stack_chk_guard_00168028 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(uVar6);
}

