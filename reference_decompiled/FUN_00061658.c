
/* WARNING: Removing unreachable block (ram,0x00061b5c) */
/* WARNING: Type propagation algorithm not settling */

void FUN_00061658(long param_1,undefined8 param_2)

{
  uint uVar1;
  undefined8 uVar2;
  int *piVar3;
  long lVar4;
  undefined8 *puVar5;
  size_t sVar6;
  undefined8 *******pppppppuVar7;
  ulong *puVar8;
  long *plVar9;
  int iVar10;
  int *piVar11;
  bool bVar12;
  ulong uVar13;
  long lVar14;
  ulong *puVar15;
  undefined8 *******local_170 [2];
  undefined7 local_160;
  char cStack_159;
  undefined8 *******local_158;
  size_t local_150;
  undefined8 local_148;
  void *local_140;
  undefined8 uStack_138;
  ulong local_130;
  void *local_120;
  undefined8 uStack_118;
  ulong local_110;
  void *local_100;
  undefined8 uStack_f8;
  ulong local_f0;
  undefined8 *******local_e0;
  undefined6 uStack_d8;
  undefined2 uStack_d2;
  undefined6 uStack_d0;
  undefined1 uStack_ca;
  char cStack_c9;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  ulong local_a0 [5];
  long local_78;
  
  local_78 = *(long *)PTR____stack_chk_guard_00168028;
  uVar2 = __dyld_get_image_vmaddr_slide(0);
  piVar3 = (int *)__dyld_get_image_header(0);
  if ((((piVar3 != (int *)0x0) && (*piVar3 == -0x1120531)) && (piVar3[1] == 0x100000c)) &&
     ((piVar3[3] == 2 && (iVar10 = piVar3[4], iVar10 != 0)))) {
    bVar12 = false;
    piVar11 = piVar3 + 8;
    do {
      uVar13 = (long)(piVar3 + 8) + ((ulong)(uint)piVar3[5] - (long)piVar11);
      if ((long)uVar13 < 8) goto LAB_0006182c;
      uVar1 = piVar11[1];
      if (uVar1 < 8 || uVar13 < uVar1) goto LAB_0006182c;
      if (0x17 < uVar1 && *piVar11 == 0x1b) {
        bVar12 = *(long *)(piVar11 + 2) == 0x59317c7611781743 &&
                 *(long *)(piVar11 + 4) == -0x67ec5eec3f11ff7e;
      }
      piVar11 = (int *)((long)piVar11 + (ulong)uVar1);
      iVar10 = iVar10 + -1;
    } while (iVar10 != 0);
    if (bVar12) {
      uVar13 = FUN_00061db8(uVar2);
      local_a0[1] = 0;
      local_a0[0] = 0;
      local_a0[3] = 0;
      local_a0[2] = 0;
      if ((uVar13 & 1) != 0) {
        uVar13 = FUN_00061fa0(&PTR_s_world_camera_00169338,uVar2);
        local_a0[0] = uVar13;
        lVar4 = FUN_00061fa0(&PTR_s_world_model_00169350,uVar2);
        local_a0[1] = lVar4;
        local_a0[2] = FUN_00061fa0(&PTR_s_world_scene_00169368,uVar2);
        bVar12 = local_a0[2] != 0;
        local_a0[3] = FUN_00061fa0(&PTR_s_world_space_object_00169380,uVar2);
        bVar12 = local_a0[3] != 0 && ((lVar4 != 0 && uVar13 != 0) && bVar12);
        goto LAB_00061858;
      }
    }
  }
LAB_0006182c:
  local_a0[3] = 0;
  local_a0[2] = 0;
  local_a0[1] = 0;
  local_a0[0] = 0;
  bVar12 = false;
LAB_00061858:
  cStack_c9 = '\x16';
  uStack_ca = 0;
  uStack_d0 = 0x203d204b4f5f;
  uStack_d2 = 0x454c;
  uStack_d8 = 0x49464f52505f;
  local_e0 = (undefined8 *******)0x5053455f4141525f;
  puVar5 = (undefined8 *)std::string::append((char *)&local_e0);
  uStack_b8 = puVar5[1];
  local_c0 = *puVar5;
  local_b0 = puVar5[2];
  puVar5[1] = 0;
  puVar5[2] = 0;
  *puVar5 = 0;
  if (cStack_c9 < '\0') {
    operator_delete(local_e0,CONCAT17(cStack_c9,CONCAT16(uStack_ca,uStack_d0)) & 0x7fffffffffffffff)
    ;
  }
  std::string::append((char *)&local_c0);
  if (bVar12) {
    lVar4 = 0;
    puVar15 = local_a0;
    do {
      lVar14 = *(long *)((long)&PTR_s_world_camera_00169338 + lVar4);
      sVar6 = _strlen((char *)(lVar14 + 6));
      if (0x7fffffffffffffef < sVar6) {
                    /* WARNING: Subroutine does not return */
        FUN_0004dc80(&local_158);
      }
      if (sVar6 < 0x17) {
        local_148 = CONCAT17((char)sVar6,(undefined7)local_148);
        pppppppuVar7 = &local_158;
        if (sVar6 != 0) goto LAB_0006193c;
      }
      else {
        uVar13 = (sVar6 | 0xf) + 1;
        pppppppuVar7 = operator_new(uVar13);
        local_148 = uVar13 | 0x8000000000000000;
        local_158 = pppppppuVar7;
        local_150 = sVar6;
LAB_0006193c:
        _memmove(pppppppuVar7,(void *)(lVar14 + 6),sVar6);
      }
      *(undefined1 *)((long)pppppppuVar7 + sVar6) = 0;
      puVar5 = (undefined8 *)std::string::insert((ulong)&local_158,(char *)0x0);
      uStack_138 = puVar5[1];
      local_140 = (void *)*puVar5;
      local_130 = puVar5[2];
      puVar5[1] = 0;
      puVar5[2] = 0;
      *puVar5 = 0;
      puVar5 = (undefined8 *)std::string::append((char *)&local_140);
      uStack_118 = puVar5[1];
      local_120 = (void *)*puVar5;
      local_110 = puVar5[2];
      puVar5[1] = 0;
      puVar5[2] = 0;
      *puVar5 = 0;
      std::to_string(*puVar15);
      pppppppuVar7 = local_170[0];
      if (-1 < cStack_159) {
        pppppppuVar7 = local_170;
      }
      puVar5 = (undefined8 *)std::string::append((char *)&local_120,(ulong)pppppppuVar7);
      uStack_f8 = puVar5[1];
      local_100 = (void *)*puVar5;
      local_f0 = puVar5[2];
      puVar5[1] = 0;
      puVar5[2] = 0;
      *puVar5 = 0;
      puVar8 = (ulong *)std::string::append((char *)&local_100);
      local_e0 = (undefined8 *******)*puVar8;
      uVar13 = puVar8[2];
      uStack_d0 = (undefined6)uVar13;
      uStack_ca = (undefined1)(uVar13 >> 0x30);
      cStack_c9 = (char)(uVar13 >> 0x38);
      uStack_d8 = (undefined6)puVar8[1];
      uStack_d2 = (undefined2)(puVar8[1] >> 0x30);
      puVar8[1] = 0;
      puVar8[2] = 0;
      *puVar8 = 0;
      pppppppuVar7 = local_e0;
      if (-1 < (long)uVar13) {
        pppppppuVar7 = &local_e0;
      }
      std::string::append((char *)&local_c0,(ulong)pppppppuVar7);
      if (cStack_c9 < '\0') {
        operator_delete(local_e0,CONCAT17(cStack_c9,CONCAT16(uStack_ca,uStack_d0)) &
                                 0x7fffffffffffffff);
      }
      if ((long)local_f0 < 0) {
        operator_delete(local_100,local_f0 & 0x7fffffffffffffff);
      }
      if (cStack_159 < '\0') {
        operator_delete(local_170[0],CONCAT17(cStack_159,local_160) & 0x7fffffffffffffff);
      }
      if ((long)local_110 < 0) {
        operator_delete(local_120,local_110 & 0x7fffffffffffffff);
      }
      if ((long)local_130 < 0) {
        operator_delete(local_140,local_130 & 0x7fffffffffffffff);
      }
      if ((long)local_148 < 0) {
        operator_delete(local_158,local_148 & 0x7fffffffffffffff);
      }
      lVar4 = lVar4 + 0x18;
      puVar15 = puVar15 + 1;
    } while (lVar4 != 0x60);
  }
  std::string::append((char *)&local_c0);
  plVar9 = (long *)(**(code **)(param_1 + 0x28))(&local_c0,0x101,param_2,param_2,0);
  if (plVar9 == (long *)0x0) {
    (**(code **)(param_1 + 0x30))();
  }
  else {
    lVar4 = *plVar9;
    *plVar9 = lVar4 + -1;
    if (lVar4 + -1 == 0) {
      (**(code **)(plVar9[1] + 0x30))();
    }
  }
  if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

