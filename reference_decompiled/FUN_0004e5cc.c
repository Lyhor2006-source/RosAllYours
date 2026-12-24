
void FUN_0004e5cc(undefined8 param_1,ulong param_2,int param_3)

{
  undefined4 *puVar1;
  int iVar2;
  long lVar3;
  undefined1 *puVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  long lVar8;
  ulong uVar9;
  ulong uVar10;
  undefined8 *puVar11;
  void *pvVar12;
  undefined8 uVar13;
  undefined8 *puVar14;
  ulong *puVar15;
  ulong *puVar16;
  undefined1 *puVar17;
  undefined1 *puVar18;
  undefined1 *puVar19;
  ulong *puVar20;
  undefined8 *puVar21;
  ulong uVar22;
  undefined8 *puVar23;
  uint uVar24;
  undefined8 *puVar25;
  long lVar26;
  undefined1 *puVar27;
  undefined8 uVar28;
  undefined8 uVar29;
  undefined4 local_fc;
  ulong *local_f8;
  ulong *local_f0;
  long local_e8;
  undefined4 *local_e0;
  undefined4 *local_d8;
  long local_d0;
  void *local_c8;
  void *local_c0;
  long local_b8;
  undefined8 local_b0;
  undefined1 *local_a8;
  undefined1 *puStack_a0;
  undefined1 *local_98;
  undefined1 *local_90;
  undefined1 *puStack_88;
  undefined1 *local_80;
  long local_78;
  
  local_78 = *(long *)PTR____stack_chk_guard_00168028;
  uVar24 = (uint)param_2;
  if (param_3 != 0) {
    if (uVar24 < 0x18) {
      if ((0x900214U >> (ulong)(uVar24 & 0x1f) & 1) == 0) {
        if (uVar24 != 10) goto LAB_0004e6bc;
        std::mutex::lock();
        std::string::assign(&DAT_001704e0);
      }
      else {
        std::mutex::lock();
        std::string::assign(&DAT_0016fa90 + (param_2 & 0xffffffff) * 0x108);
      }
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        std::mutex::unlock();
        return;
      }
      goto LAB_0004f61c;
    }
LAB_0004e6bc:
    iVar6 = FUN_0003eefc(2);
    if ((((iVar6 != 0) && (iVar6 = FUN_00070314(), iVar6 != 0)) &&
        (lVar8 = FUN_0007011c(), lVar8 != 0)) && (lVar8 = FUN_00070754(), lVar8 != 0)) {
      FUN_000716a0();
      iVar6 = FUN_00073ff4();
      if (iVar6 != 0) {
        FUN_000716a0();
        uVar9 = FUN_0007c660();
        if (((uVar9 >> 0x20 != 0) && (uVar10 = FUN_0007011c(), uVar9 != uVar10)) &&
           ((uVar24 == 8 ||
            ((uVar24 == 0xd || (uVar9 = FUN_0004f79c(param_1,param_2), (uVar9 & 1) == 0))))))
        goto LAB_0004e744;
      }
    }
    goto switchD_0004e764_caseD_17;
  }
LAB_0004e744:
  switch(param_2 & 0xffffffff) {
  case 0:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_0004938c();
        return;
      }
      goto LAB_0004f61c;
    }
    FUN_0004908c();
    break;
  case 1:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_00049738();
        return;
      }
      goto LAB_0004f61c;
    }
    FUN_00049414();
    break;
  case 2:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_00049818();
        return;
      }
      goto LAB_0004f61c;
    }
    FUN_000497c0();
    break;
  case 3:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_00049b70();
        return;
      }
      goto LAB_0004f61c;
    }
    FUN_000498a0();
    break;
  case 4:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_00049c50();
        return;
      }
      goto LAB_0004f61c;
    }
    FUN_00049bf8();
    break;
  case 5:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_00049f68();
        return;
      }
      goto LAB_0004f61c;
    }
    FUN_00049cd8();
    break;
  case 6:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_0004a340();
        return;
      }
    }
    else if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
      FUN_0004a020();
      return;
    }
    goto LAB_0004f61c;
  case 7:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_0004a660();
        return;
      }
      goto LAB_0004f61c;
    }
    FUN_0004a3c8();
    break;
  case 8:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_0004a950();
        return;
      }
    }
    else if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
      FUN_0004a6e8();
      return;
    }
    goto LAB_0004f61c;
  case 9:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_0004aa44();
        return;
      }
      goto LAB_0004f61c;
    }
    FUN_0004a9ec();
    break;
  case 10:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_0004ab24();
        return;
      }
      goto LAB_0004f61c;
    }
    FUN_0004aacc();
    break;
  case 0xb:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_0004aee4();
        return;
      }
      goto LAB_0004f61c;
    }
    FUN_0004abac();
    break;
  case 0xc:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_0004b9e4();
        return;
      }
      goto LAB_0004f61c;
    }
    FUN_0004af94();
    break;
  case 0xd:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_0004c434();
        return;
      }
    }
    else if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
      FUN_0004bac8();
      return;
    }
    goto LAB_0004f61c;
  case 0xe:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_0004c8fc();
        return;
      }
      goto LAB_0004f61c;
    }
    FUN_0004c6ec();
    break;
  case 0xf:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_0004cc48();
        return;
      }
      goto LAB_0004f61c;
    }
    FUN_0004c984();
    break;
  case 0x10:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_0004cfb8();
        return;
      }
      goto LAB_0004f61c;
    }
    FUN_0004ccd0();
    break;
  case 0x11:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        FUN_0004d468();
        return;
      }
      goto LAB_0004f61c;
    }
    FUN_0004d040();
    break;
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x16:
    if (param_3 == 0) {
      lVar8 = (param_2 & 0xffffffff) * 0x108;
      std::mutex::lock();
      iVar6 = FUN_00042be0(&DAT_0016fa18 + (param_2 & 0xffffffff) * 0x21);
      *(undefined1 *)((long)&DAT_0016fa78 + lVar8 + 2) = (&DAT_0016fa70)[lVar8];
      *(byte *)((long)&DAT_0016fa78 + lVar8 + 3) = (byte)iVar6 ^ 1;
      *(undefined1 *)((long)&DAT_0016fa78 + lVar8 + 1) = 0;
      std::string::assign(&DAT_0016fa90 + lVar8);
      if (iVar6 != 0) {
        FUN_00041aa4(&DAT_0016fa18 + (param_2 & 0xffffffff) * 0x21);
      }
LAB_0004e810:
      std::mutex::unlock();
      goto switchD_0004e764_default;
    }
    if (uVar24 == 0x14) {
      std::mutex::lock();
      std::string::assign(&DAT_00170f30);
      std::mutex::unlock();
      break;
    }
    iVar6 = FUN_0003eefc(2);
    if ((((iVar6 != 0) && (iVar6 = FUN_00070314(), iVar6 != 0)) &&
        (lVar8 = FUN_0007011c(), lVar8 != 0)) && (lVar8 = FUN_00070754(), lVar8 != 0)) {
      FUN_000716a0();
      iVar6 = FUN_00073ff4();
      if (iVar6 != 0) {
        FUN_000716a0();
        uVar9 = FUN_0007c660();
        if ((uVar9 >> 0x20 != 0) && (uVar10 = FUN_0007011c(), uVar9 != uVar10)) {
          param_2 = param_2 & 0xffffffff;
          lVar8 = param_2 * 0x108;
          puVar25 = &DAT_0016fa18 + param_2 * 0x21;
          std::mutex::lock();
          *(undefined1 *)((long)&DAT_0016fa78 + lVar8 + 1) = 1;
          FUN_0003f120(&local_c8);
          local_e0 = (undefined4 *)0x0;
          local_d8 = (undefined4 *)0x0;
          local_d0 = 0;
          if ((int)uVar24 < 0x15) {
            if (uVar24 != 0x12) {
              local_b0 = (undefined1 *)CONCAT44(local_b0._4_4_,0x10f46b);
              FUN_00050aa4(&local_e0,&local_b0,(long)&local_b0 + 4);
              iVar6 = 0x4e4a;
              goto LAB_0004f408;
            }
            local_b0 = (undefined1 *)0x5facb00031136;
            FUN_00050aa4(&local_e0,&local_b0,&local_a8);
            iVar6 = 0x4e32;
            uVar13 = 0x31;
          }
          else {
            if (uVar24 == 0x15) {
              local_b0 = (undefined1 *)CONCAT44(local_b0._4_4_,0x15fb5);
              FUN_00050aa4(&local_e0,&local_b0,(long)&local_b0 + 4);
              iVar6 = 0x4e39;
            }
            else {
              local_b0 = (undefined1 *)CONCAT44(local_b0._4_4_,0x10f4cd);
              FUN_00050aa4(&local_e0,&local_b0,(long)&local_b0 + 4);
              iVar6 = 0x4e31;
            }
LAB_0004f408:
            uVar13 = 0x19;
          }
          puVar5 = local_d8;
          local_f8 = (ulong *)0x0;
          local_f0 = (ulong *)0x0;
          local_e8 = 0;
          for (puVar1 = local_e0; puVar1 != puVar5; puVar1 = puVar1 + 1) {
            FUN_000414e0(&local_b0,&local_c8,0,*puVar1,0,iVar6,uVar13,250000);
            FUN_000507ac(&local_f8,local_f0,local_b0,local_a8);
            if (local_b0 != (undefined1 *)0x0) {
              local_a8 = local_b0;
              operator_delete(local_b0,(long)puStack_a0 - (long)local_b0);
            }
          }
          std::__sort<std::__less<unsigned_long,unsigned_long>&,unsigned_long*>
                    (local_f8,local_f0,(__less *)&local_b0);
          puVar20 = local_f8;
          if (local_f8 != local_f0) {
            puVar16 = local_f8 + 1;
            do {
              puVar15 = puVar16;
              if (puVar15 == local_f0) goto LAB_0004f510;
              puVar16 = puVar15 + 1;
            } while (puVar15[-1] != *puVar15);
            puVar20 = puVar15 + -1;
            uVar9 = puVar15[-1];
            for (; puVar16 != local_f0; puVar16 = puVar16 + 1) {
              uVar10 = *puVar16;
              if (uVar9 != uVar10) {
                puVar20 = puVar20 + 1;
                *puVar20 = uVar10;
              }
              uVar9 = uVar10;
            }
            puVar20 = puVar20 + 1;
          }
          if (puVar20 != local_f0) {
            _memmove(puVar20,local_f0,0);
            local_f0 = puVar20;
          }
LAB_0004f510:
          FUN_00041aa4(puVar25);
          puVar15 = local_f0;
          local_fc = 0x4e24;
          puVar16 = local_f8;
          for (puVar20 = local_f8; puVar20 != puVar15; puVar20 = puVar20 + 1) {
            uVar9 = *puVar20;
            local_b0 = (undefined1 *)((ulong)local_b0 & 0xffffffff00000000);
            iVar7 = FUN_0003ebf4(uVar9,&local_b0,4);
            iVar2 = 0;
            if ((int)local_b0 == iVar6) {
              iVar2 = iVar7;
            }
            if (iVar2 != 0) {
              FUN_00041c20(puVar25,uVar9,&local_fc,4);
            }
            puVar16 = local_f0;
          }
          (&DAT_0016fa80)[param_2 * 0x21] = (long)puVar16 - (long)local_f8 >> 3;
          FUN_000424f8(&local_b0,puVar25);
          (&DAT_0016fa88)[param_2 * 0x21] = local_a8;
          *(undefined1 *)((long)&DAT_0016fa78 + lVar8 + 2) = (&DAT_0016fa70)[lVar8];
          *(undefined1 *)((long)&DAT_0016fa78 + lVar8 + 1) = 0;
          std::string::assign(&DAT_0016fa90 + lVar8);
          if (local_f8 != (ulong *)0x0) {
            local_f0 = local_f8;
            operator_delete(local_f8,local_e8 - (long)local_f8);
          }
          if (local_e0 != (undefined4 *)0x0) {
            local_d8 = local_e0;
            operator_delete(local_e0,local_d0 - (long)local_e0);
          }
          if (local_c8 != (void *)0x0) {
            local_c0 = local_c8;
            operator_delete(local_c8,local_b8 - (long)local_c8);
          }
          goto LAB_0004e810;
        }
      }
    }
    goto LAB_0004e890;
  case 0x17:
    goto switchD_0004e764_caseD_17;
  case 0x18:
    if (param_3 == 0) {
      if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
        uVar13 = 0;
        goto LAB_0004ef34;
      }
    }
    else if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
      uVar13 = 1;
LAB_0004ef34:
      FUN_0004d4f0(param_1,0x18,uVar13);
      return;
    }
    goto LAB_0004f61c;
  case 0x19:
  case 0x1a:
    FUN_0004d4f0(param_1,param_2);
    goto joined_r0x0004e834;
  default:
switchD_0004e764_default:
joined_r0x0004e834:
    if (param_3 != 0) {
LAB_0004e890:
      if ((0x1a < uVar24) || ((0x7002140U >> (ulong)(uVar24 & 0x1f) & 1) == 0)) break;
    }
    goto switchD_0004e764_caseD_17;
  }
  lVar8 = (long)(int)uVar24 * 0x108;
  std::mutex::lock();
  if ((&DAT_0016fa70)[lVar8] != '\0') {
    std::mutex::lock();
    puVar25 = &DAT_00171640;
    puVar14 = DAT_00171640;
    while (puVar21 = puVar25, puVar14 != (undefined8 *)0x0) {
      while (puVar11 = puVar14, puVar25 = puVar11, *(int *)(puVar11 + 4) <= (int)uVar24) {
        if ((int)uVar24 <= *(int *)(puVar11 + 4)) goto LAB_0004eb14;
        puVar14 = (undefined8 *)puVar11[1];
        if ((undefined8 *)puVar11[1] == (undefined8 *)0x0) {
          puVar21 = puVar11 + 1;
          goto LAB_0004eabc;
        }
      }
      puVar14 = (undefined8 *)*puVar11;
    }
LAB_0004eabc:
    puVar11 = operator_new(0x40);
    *(uint *)(puVar11 + 4) = uVar24;
    puVar11[6] = 0;
    puVar11[7] = 0;
    puVar11[5] = 0;
    *puVar11 = 0;
    puVar11[1] = 0;
    puVar11[2] = puVar25;
    *puVar21 = puVar11;
    if ((long *)*DAT_00171638 != (long *)0x0) {
      DAT_00171638 = (long *)*DAT_00171638;
    }
    FUN_00047668(DAT_00171640,puVar11);
    DAT_00171648 = DAT_00171648 + 1;
LAB_0004eb14:
    lVar3 = puVar11[5];
    for (lVar26 = puVar11[6]; lVar3 != lVar26; lVar26 = lVar26 + -0x38) {
      pvVar12 = *(void **)(lVar26 + -0x18);
      if (pvVar12 != (void *)0x0) {
        *(void **)(lVar26 + -0x10) = pvVar12;
        operator_delete(pvVar12,*(long *)(lVar26 + -8) - (long)pvVar12);
      }
      pvVar12 = *(void **)(lVar26 + -0x30);
      if (pvVar12 != (void *)0x0) {
        *(void **)(lVar26 + -0x28) = pvVar12;
        operator_delete(pvVar12,*(long *)(lVar26 + -0x20) - (long)pvVar12);
      }
    }
    puVar11[6] = lVar3;
    puVar14 = *(undefined8 **)(&DAT_0016fa60 + lVar8);
    for (puVar25 = *(undefined8 **)(&DAT_0016fa58 + lVar8); puVar25 != puVar14;
        puVar25 = puVar25 + 9) {
      if (((*(char *)(puVar25 + 8) != '\0') && (puVar25[2] != puVar25[3])) &&
         (puVar25[5] != puVar25[6])) {
        puVar27 = (undefined1 *)*puVar25;
        puStack_a0 = (undefined1 *)0x0;
        local_98 = (undefined1 *)0x0;
        local_a8 = (undefined1 *)0x0;
        uVar9 = puVar25[3] - puVar25[2];
        local_b0 = puVar27;
        if (uVar9 != 0) {
          if ((long)uVar9 < 0) {
                    /* WARNING: Subroutine does not return */
            FUN_00047464(&local_a8);
          }
          local_a8 = operator_new(uVar9);
          local_98 = local_a8 + uVar9;
          puVar18 = (undefined1 *)puVar25[2];
          puVar4 = (undefined1 *)puVar25[3];
          puStack_a0 = local_a8;
          if (puVar18 != puVar4) {
            uVar9 = (long)puVar4 - (long)puVar18;
            puVar17 = local_a8;
            puVar19 = puVar18;
            if ((7 < uVar9) && ((ulong)((long)puVar18 - (long)local_a8) < 0xffffffffffffffe1)) {
              if (uVar9 < 0x20) {
                uVar22 = 0;
              }
              else {
                uVar22 = uVar9 & 0xffffffffffffffe0;
                puStack_a0 = local_a8 + uVar22;
                puVar21 = (undefined8 *)(local_a8 + 0x10);
                puVar23 = (undefined8 *)(puVar18 + 0x10);
                uVar10 = uVar9 & 0xffffffffffffffe0;
                do {
                  uVar13 = puVar23[-2];
                  uVar29 = puVar23[1];
                  uVar28 = *puVar23;
                  puVar21[-1] = puVar23[-1];
                  puVar21[-2] = uVar13;
                  puVar21[1] = uVar29;
                  *puVar21 = uVar28;
                  puVar21 = puVar21 + 4;
                  puVar23 = puVar23 + 4;
                  uVar10 = uVar10 - 0x20;
                } while (uVar10 != 0);
                if (uVar9 == uVar22) goto LAB_0004ecb8;
                puVar17 = puStack_a0;
                puVar19 = puVar18 + uVar22;
                if ((uVar9 & 0x18) == 0) goto LAB_0004eca4;
              }
              uVar10 = uVar9 & 0xfffffffffffffff8;
              puStack_a0 = local_a8 + uVar10;
              lVar8 = uVar22 - uVar10;
              puVar21 = (undefined8 *)(puVar18 + uVar22);
              puVar23 = (undefined8 *)(local_a8 + uVar22);
              do {
                *puVar23 = *puVar21;
                lVar8 = lVar8 + 8;
                puVar21 = puVar21 + 1;
                puVar23 = puVar23 + 1;
              } while (lVar8 != 0);
              puVar17 = puStack_a0;
              puVar19 = puVar18 + uVar10;
              if (uVar9 == uVar10) goto LAB_0004ecb8;
            }
LAB_0004eca4:
            do {
              puVar18 = puVar19 + 1;
              puStack_a0 = puVar17 + 1;
              *puVar17 = *puVar19;
              puVar17 = puStack_a0;
              puVar19 = puVar18;
            } while (puVar18 != puVar4);
          }
        }
LAB_0004ecb8:
        puStack_88 = (undefined1 *)0x0;
        local_80 = (undefined1 *)0x0;
        local_90 = (undefined1 *)0x0;
        uVar9 = puVar25[6] - puVar25[5];
        if (uVar9 != 0) {
          if ((long)uVar9 < 0) {
                    /* WARNING: Subroutine does not return */
            FUN_00047464(&local_90);
          }
          local_90 = operator_new(uVar9);
          local_80 = local_90 + uVar9;
          puVar18 = (undefined1 *)puVar25[5];
          puVar4 = (undefined1 *)puVar25[6];
          puStack_88 = local_90;
          if (puVar18 != puVar4) {
            uVar9 = (long)puVar4 - (long)puVar18;
            puVar17 = local_90;
            puVar19 = puVar18;
            if ((7 < uVar9) && ((ulong)((long)puVar18 - (long)local_90) < 0xffffffffffffffe1)) {
              if (uVar9 < 0x20) {
                uVar22 = 0;
              }
              else {
                uVar22 = uVar9 & 0xffffffffffffffe0;
                puStack_88 = local_90 + uVar22;
                puVar21 = (undefined8 *)(local_90 + 0x10);
                puVar23 = (undefined8 *)(puVar18 + 0x10);
                uVar10 = uVar9 & 0xffffffffffffffe0;
                do {
                  uVar13 = puVar23[-2];
                  uVar29 = puVar23[1];
                  uVar28 = *puVar23;
                  puVar21[-1] = puVar23[-1];
                  puVar21[-2] = uVar13;
                  puVar21[1] = uVar29;
                  *puVar21 = uVar28;
                  puVar21 = puVar21 + 4;
                  puVar23 = puVar23 + 4;
                  uVar10 = uVar10 - 0x20;
                } while (uVar10 != 0);
                if (uVar9 == uVar22) goto LAB_0004edb8;
                puVar17 = puStack_88;
                puVar19 = puVar18 + uVar22;
                if ((uVar9 & 0x18) == 0) goto LAB_0004eda4;
              }
              uVar10 = uVar9 & 0xfffffffffffffff8;
              puStack_88 = local_90 + uVar10;
              lVar8 = uVar22 - uVar10;
              puVar21 = (undefined8 *)(puVar18 + uVar22);
              puVar23 = (undefined8 *)(local_90 + uVar22);
              do {
                *puVar23 = *puVar21;
                lVar8 = lVar8 + 8;
                puVar21 = puVar21 + 1;
                puVar23 = puVar23 + 1;
              } while (lVar8 != 0);
              puVar17 = puStack_88;
              puVar19 = puVar18 + uVar10;
              if (uVar9 == uVar10) goto LAB_0004edb8;
            }
LAB_0004eda4:
            do {
              puVar18 = puVar19 + 1;
              puStack_88 = puVar17 + 1;
              *puVar17 = *puVar19;
              puVar17 = puStack_88;
              puVar19 = puVar18;
            } while (puVar18 != puVar4);
          }
        }
LAB_0004edb8:
        puVar21 = (undefined8 *)puVar11[6];
        if (puVar21 < (undefined8 *)puVar11[7]) {
          *puVar21 = puVar27;
          puVar21[1] = 0;
          puVar21[3] = 0;
          puVar21[4] = 0;
          puVar21[2] = 0;
          puVar21[2] = puStack_a0;
          puVar21[1] = local_a8;
          puVar21[3] = local_98;
          local_a8 = (undefined1 *)0x0;
          puStack_a0 = (undefined1 *)0x0;
          puVar21[5] = 0;
          puVar21[6] = 0;
          puVar21[5] = puStack_88;
          puVar21[4] = local_90;
          puVar21[6] = local_80;
          puStack_88 = (undefined1 *)0x0;
          local_80 = (undefined1 *)0x0;
          local_98 = (undefined1 *)0x0;
          local_90 = (undefined1 *)0x0;
          puVar11[6] = puVar21 + 7;
        }
        else {
          FUN_00050bf8(puVar11 + 5,&local_b0);
          if (local_90 != (undefined1 *)0x0) {
            puStack_88 = local_90;
            operator_delete(local_90,(long)local_80 - (long)local_90);
          }
        }
        if (local_a8 != (undefined1 *)0x0) {
          puStack_a0 = local_a8;
          operator_delete(local_a8,(long)local_98 - (long)local_a8);
        }
      }
    }
    std::mutex::unlock();
  }
  std::mutex::unlock();
switchD_0004e764_caseD_17:
  if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
    return;
  }
LAB_0004f61c:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

