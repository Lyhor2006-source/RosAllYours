
void FUN_0006099c(long *param_1,char *param_2,undefined8 param_3,int param_4)

{
  code *address;
  undefined *puVar1;
  int iVar2;
  kern_return_t kVar3;
  long lVar4;
  ulong uVar5;
  ulong uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  long lVar9;
  long lVar10;
  long lVar11;
  long *plVar12;
  char *pcVar13;
  code *pcVar14;
  char *pcVar15;
  code *local_c0;
  code *pcStack_b8;
  code *local_b0;
  code *pcStack_a8;
  code *local_a0;
  code *local_98;
  code *local_90;
  undefined8 local_88;
  vm_size_t local_80;
  long local_78;
  long lStack_70;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_00168028;
  if (param_2[0x17] < '\0') {
    **(undefined1 **)param_2 = 0;
    param_2[8] = '\0';
    param_2[9] = '\0';
    param_2[10] = '\0';
    param_2[0xb] = '\0';
    param_2[0xc] = '\0';
    param_2[0xd] = '\0';
    param_2[0xe] = '\0';
    param_2[0xf] = '\0';
  }
  else {
    *param_2 = '\0';
    param_2[0x17] = '\0';
  }
  iVar2 = FUN_0003eefc(2);
  if ((((iVar2 != 0) && (iVar2 = FUN_00070314(), iVar2 != 0)) &&
      (lVar4 = FUN_0007011c(), lVar4 != 0)) && (lVar4 = FUN_00070754(), lVar4 != 0)) {
    FUN_000716a0();
    iVar2 = FUN_00073ff4();
    if (iVar2 != 0) {
      FUN_000716a0();
      uVar5 = FUN_0007c660();
      if ((uVar5 >> 0x20 != 0) && (uVar6 = FUN_0007011c(), uVar5 != uVar6)) {
        local_88 = param_3;
        FUN_00060e68(&local_88,"Resolving Python runtime");
        local_90 = (code *)0x0;
        pcStack_a8 = (code *)0x0;
        local_b0 = (code *)0x0;
        local_98 = (code *)0x0;
        local_a0 = (code *)0x0;
        pcStack_b8 = (code *)0x0;
        local_c0 = (code *)0x0;
        iVar2 = FUN_00060f80(&local_c0,param_2);
        if (iVar2 == 0) {
          uVar7 = 0;
          pcVar13 = "Runtime resolution failed";
        }
        else {
          FUN_00060e68(&local_88,"Checking interpreter readiness");
          iVar2 = (*local_c0)();
          if (iVar2 == 0) {
            std::string::assign(param_2);
            uVar7 = 0;
            pcVar13 = "Interpreter not ready";
          }
          else {
            FUN_00060e68(&local_88,"Waiting for Python GIL");
            uVar8 = (*pcStack_b8)();
            FUN_00060e68(&local_88,"Python GIL acquired; accessing isolated external runtime module"
                        );
            lVar4 = (*pcStack_a8)("raa_runtime_mod");
            if ((lVar4 == 0) || (lVar4 = (*local_a0)(), lVar4 == 0)) {
LAB_00060dec:
              FUN_00060e68(&local_88,"Installing payload and scheduling first game callback");
LAB_00060dfc:
              uVar5 = *(ulong *)(param_2 + 8);
              if ((param_2[0x17] & 0x80U) == 0) {
                uVar5 = (ulong)(byte)param_2[0x17];
              }
              if (uVar5 == 0) {
                std::string::assign(param_2);
              }
              (*local_90)();
              uVar7 = 0;
              pcVar13 = "Payload installation failed";
            }
            else {
              lVar9 = __dyld_get_image_vmaddr_slide(0);
              puVar1 = PTR__mach_task_self__001681c8;
              local_78 = 0;
              lStack_70 = 0;
              address = (code *)(lVar9 + 0x101c520e0);
              if (address == (code *)0x0) {
                pcVar14 = (code *)0x0;
                pcVar13 = section_00000068.segname + 0xc;
LAB_00060c20:
                lStack_70 = 0;
                local_78 = 0;
                local_80 = 0;
                kVar3 = _vm_read_overwrite(*(vm_map_t *)puVar1,(vm_address_t)pcVar13,0x10,
                                           (vm_address_t)&local_78,&local_80);
                pcVar15 = (char *)0x0;
                if (((kVar3 == 0) && (local_80 == 0x10)) &&
                   (pcVar15 = (char *)0x0,
                   local_78 == -0x56feb00b2eff3c01 && lStack_70 == -0x6eff7c0256fd8403)) {
                  pcVar15 = pcVar13;
                }
              }
              else {
                local_80 = 0;
                kVar3 = _vm_read_overwrite(*(vm_map_t *)PTR__mach_task_self__001681c8,
                                           (vm_address_t)address,0x10,(vm_address_t)&local_78,
                                           &local_80);
                pcVar14 = (code *)0x0;
                if (((kVar3 == 0) && (local_80 == 0x10)) &&
                   (pcVar14 = (code *)0x0,
                   local_78 == -0x56fe84025641b00c && lStack_70 == -0x55fffc0c6effbc03)) {
                  pcVar14 = address;
                }
                local_78 = 0;
                lStack_70 = 0;
                pcVar13 = (char *)(lVar9 + 0x101c52164);
                if (pcVar13 != (char *)0x0) goto LAB_00060c20;
                pcVar15 = (char *)0x0;
              }
              lVar9 = (*pcStack_a8)("sys");
              if ((((lVar9 == 0) || (lVar9 = (*local_a0)(), pcVar14 == (code *)0x0)) ||
                  (((lVar9 == 0 ||
                    ((((lVar9 = (*pcVar14)(lVar9,"modules"), lVar9 == 0 ||
                       (lVar9 = (*pcVar14)(lVar9,"__builtin__"), lVar9 == 0)) ||
                      (lVar10 = (*local_a0)(), pcVar15 == (char *)0x0)) ||
                     ((lVar10 == 0 || (lVar11 = (*pcVar14)(lVar10,"int"), lVar11 == 0)))))) ||
                   (lVar10 = (*pcVar14)(lVar10,"bool"), lVar10 == 0)))) ||
                 (iVar2 = (*(code *)pcVar15)(lVar4,"__builtins__",lVar9), iVar2 < 0)) {
                std::string::assign(param_2);
                (*local_90)();
                goto LAB_00060dec;
              }
              if (param_4 != 0) {
                FUN_00060e68(&local_88,"Publishing native ESP type profile");
                FUN_00061658(&local_c0,lVar4);
                FUN_00060e68(&local_88,"Installing native ESP callback bindings");
                uVar5 = FUN_00062154(&local_c0,lVar4);
                if ((uVar5 & 1) == 0) {
                  (*local_90)();
                }
              }
              FUN_00060e68(&local_88,"Installing payload and scheduling first game callback");
              plVar12 = (long *)*param_1;
              if (-1 < *(char *)((long)param_1 + 0x17)) {
                plVar12 = param_1;
              }
              plVar12 = (long *)(*local_98)(plVar12,0x101,lVar4,lVar4,0);
              if (plVar12 == (long *)0x0) goto LAB_00060dfc;
              lVar4 = *plVar12;
              *plVar12 = lVar4 + -1;
              if (lVar4 + -1 == 0) {
                (**(code **)(plVar12[1] + 0x30))();
              }
              pcVar13 = "Payload scheduled successfully";
              uVar7 = 1;
            }
            FUN_00060e68(&local_88,"Releasing Python GIL");
            (*local_b0)(uVar8);
          }
        }
        FUN_00060e68(&local_88,pcVar13);
        goto LAB_00060a60;
      }
    }
  }
  std::string::assign(param_2);
  uVar7 = 0;
LAB_00060a60:
  if (*(long *)PTR____stack_chk_guard_00168028 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail(uVar7);
  }
  return;
}

