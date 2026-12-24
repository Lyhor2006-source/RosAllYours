
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0004af94(void)

{
  ulong *puVar1;
  ulong *puVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  ulong *puVar6;
  ulong *puVar7;
  ulong *puVar8;
  bool bVar9;
  int iVar10;
  uint uVar11;
  long lVar12;
  ulong uVar13;
  ulong uVar14;
  undefined8 *puVar15;
  undefined8 *puVar16;
  undefined8 *puVar17;
  undefined8 *puVar18;
  ulong *puVar19;
  ulong *local_120;
  ulong *puStack_118;
  long local_110;
  ulong *local_100;
  ulong *local_f8;
  long lStack_f0;
  undefined4 local_e4;
  ulong *local_e0;
  ulong *puStack_d8;
  long lStack_d0;
  undefined8 *local_c0;
  undefined8 *puStack_b8;
  undefined8 *local_b0;
  undefined8 *local_a0;
  undefined8 *puStack_98;
  undefined8 *local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 uStack_78;
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_00168028;
  std::mutex::lock();
  if ((((DAT_00171708 != 0) && (iVar10 = FUN_0003eefc(2), iVar10 != 0)) &&
      (iVar10 = FUN_00070314(), iVar10 != 0)) &&
     ((lVar12 = FUN_0007011c(), lVar12 != 0 && (lVar12 = FUN_00070754(), lVar12 != 0)))) {
    FUN_000716a0();
    iVar10 = FUN_00073ff4();
    if (iVar10 != 0) {
      FUN_000716a0();
      uVar13 = FUN_0007c660();
      if ((uVar13 >> 0x20 != 0) && (uVar14 = FUN_0007011c(), uVar13 != uVar14)) {
        DAT_001706d8 = 0x101;
        FUN_0004b7ec();
        if ((DAT_001706d0 & 1) == 0) {
          FUN_00041aa4(&DAT_00170678);
        }
        FUN_000427a0(&DAT_00170678);
        puVar17 = DAT_00171608;
        if ((undefined8 **)DAT_00171608 != &DAT_00171610) {
LAB_0004b0c8:
          if (DAT_00171708 != 0) {
            uVar13 = puVar17[4];
            local_a0 = (undefined8 *)((ulong)local_a0 & 0xffffffff00000000);
            iVar10 = FUN_0003ebf4(uVar13,&local_a0,4);
            if ((iVar10 != 0) &&
               ((puVar19 = DAT_001706b8, (int)local_a0 == *(int *)(puVar17 + 5) ||
                ((int)local_a0 == *(int *)((long)puVar17 + 0x2c))))) {
joined_r0x0004b110:
              if (puVar19 != DAT_001706c0) goto LAB_0004b114;
              if ((int)local_a0 == *(int *)((long)puVar17 + 0x2c)) {
                puVar16 = (undefined8 *)puVar17[1];
                puVar18 = puVar17;
                if ((undefined8 *)puVar17[1] == (undefined8 *)0x0) {
                  do {
                    puVar15 = (undefined8 *)puVar18[2];
                    bVar9 = puVar18 != (undefined8 *)*puVar15;
                    puVar18 = puVar15;
                  } while (bVar9);
                }
                else {
                  do {
                    puVar15 = puVar16;
                    puVar16 = (undefined8 *)*puVar15;
                  } while ((undefined8 *)*puVar15 != (undefined8 *)0x0);
                }
                goto LAB_0004b1a4;
              }
              FUN_00041c20(&DAT_00170678,uVar13,(int *)((long)puVar17 + 0x2c),4);
              goto LAB_0004b1c8;
            }
            puVar16 = (undefined8 *)puVar17[1];
            puVar18 = puVar17;
            if ((undefined8 *)puVar17[1] == (undefined8 *)0x0) {
              do {
                puVar15 = (undefined8 *)puVar18[2];
                bVar9 = puVar18 != (undefined8 *)*puVar15;
                puVar18 = puVar15;
              } while (bVar9);
            }
            else {
              do {
                puVar15 = puVar16;
                puVar16 = (undefined8 *)*puVar15;
              } while ((undefined8 *)*puVar15 != (undefined8 *)0x0);
            }
LAB_0004b1a4:
            if (DAT_00171608 == puVar17) {
              DAT_00171608 = puVar15;
            }
            DAT_00171618 = DAT_00171618 + -1;
            FUN_00047834(DAT_00171610,puVar17);
            operator_delete(puVar17,0x30);
            goto LAB_0004b0c0;
          }
        }
LAB_0004b1f8:
        if ((DAT_00171618 == 0) && ((DAT_00171708 & 1) != 0)) {
          FUN_0003f76c(&local_c0);
          if (local_c0 == puStack_b8) {
            FUN_0003f120(&local_a0);
            if (local_c0 != (undefined8 *)0x0) {
              puStack_b8 = local_c0;
              operator_delete(local_c0,(long)local_b0 - (long)local_c0);
            }
            puStack_b8 = puStack_98;
            local_c0 = local_a0;
            local_b0 = local_90;
          }
          FUN_0003f784(&local_e0,&local_c0,0x3089705f,0x32);
          iVar10 = 0x3089705f;
          local_e4 = 0x7f7fc99e;
          puVar19 = DAT_001706b8;
          puVar1 = DAT_001706c0;
          puVar6 = local_e0;
          puVar7 = puStack_d8;
          if ((local_e0 == puStack_d8) && (DAT_00171708 != 0)) {
            local_a0 = operator_new(0x30);
            puStack_98 = local_a0 + 6;
            local_a0[1] = 0x45;
            *local_a0 = 0;
            local_a0[3] = 3;
            local_a0[2] = 0;
            local_a0[5] = 4;
            local_a0[4] = 0;
            local_90 = puStack_98;
            FUN_00040dc8(&local_100,&local_c0,&local_a0,1,0x18,0xffffffffffffffff,1);
            if (local_e0 != (ulong *)0x0) {
              puStack_d8 = local_e0;
              operator_delete(local_e0,lStack_d0 - (long)local_e0);
            }
            local_e0 = local_100;
            lStack_d0 = lStack_f0;
            puStack_d8 = local_f8;
            if ((local_100 == local_f8) && (DAT_00171708 != 0)) {
              FUN_0003f778(&local_100);
              FUN_00040dc8(&local_120,&local_100,&local_a0,1,0x18,0xffffffffffffffff,1);
              if (local_e0 != (ulong *)0x0) {
                puStack_d8 = local_e0;
                operator_delete(local_e0,lStack_d0 - (long)local_e0);
              }
              puStack_d8 = puStack_118;
              local_e0 = local_120;
              lStack_d0 = local_110;
              if (local_100 != (ulong *)0x0) {
                local_f8 = local_100;
                operator_delete(local_100,lStack_f0 - (long)local_100);
              }
            }
            local_e4 = 4;
            if (local_a0 != (undefined8 *)0x0) {
              puStack_98 = local_a0;
              operator_delete(local_a0,(long)local_90 - (long)local_a0);
            }
            iVar10 = 3;
            puVar19 = DAT_001706b8;
            puVar1 = DAT_001706c0;
            puVar6 = local_e0;
            puVar7 = puStack_d8;
          }
          while ((puVar8 = puStack_d8, DAT_001706b8 = puVar19, DAT_001706c0 = puVar1,
                 puVar6 != puStack_d8 && (uVar13 = *puVar6, DAT_00171708 != 0))) {
            do {
              if (puVar19 == puVar1) {
                local_a0 = (undefined8 *)((ulong)local_a0 & 0xffffffff00000000);
                puStack_d8 = puVar7;
                uVar11 = FUN_0003ebf4(uVar13,&local_a0,4);
                uVar3 = 0;
                if ((int)local_a0 == iVar10) {
                  uVar3 = uVar11;
                }
                if ((uVar3 & 1) != 0) {
                  FUN_00041c20(&DAT_00170678,uVar13,&local_e4,4);
                }
                break;
              }
              puVar2 = puVar19 + 8;
              uVar14 = *puVar19;
              puStack_d8 = puVar7;
              puVar19 = puVar19 + 9;
            } while ((char)*puVar2 == '\0' || uVar14 != uVar13);
            puVar19 = DAT_001706b8;
            puVar1 = DAT_001706c0;
            puVar6 = puVar6 + 1;
            puVar7 = puStack_d8;
            puStack_d8 = puVar8;
          }
          puStack_d8 = puVar7;
          if (puVar19 != puVar1) {
            do {
              if ((char)puVar19[8] != '\0' && puVar19[1] == 4) {
                uVar4 = *(undefined4 *)puVar19[2];
                uVar5 = *(undefined4 *)puVar19[5];
                uVar13 = *puVar19;
                puVar17 = &DAT_00171610;
                puVar16 = DAT_00171610;
                while (puVar18 = puVar17, puVar16 != (undefined8 *)0x0) {
                  while (puVar15 = puVar16, (ulong)puVar15[4] <= uVar13) {
                    if (uVar13 <= (ulong)puVar15[4]) goto LAB_0004b55c;
                    puVar16 = (undefined8 *)puVar15[1];
                    if ((undefined8 *)puVar15[1] == (undefined8 *)0x0) {
                      puVar17 = puVar15 + 1;
                      puVar18 = puVar15;
                      goto LAB_0004b5d8;
                    }
                  }
                  puVar17 = puVar15;
                  puVar16 = (undefined8 *)*puVar15;
                }
LAB_0004b5d8:
                puVar15 = operator_new(0x30);
                puVar15[4] = uVar13;
                puVar15[5] = 0;
                *puVar15 = 0;
                puVar15[1] = 0;
                puVar15[2] = puVar18;
                *puVar17 = puVar15;
                if ((undefined8 *)*DAT_00171608 != (undefined8 *)0x0) {
                  DAT_00171608 = (undefined8 *)*DAT_00171608;
                }
                FUN_00047668(DAT_00171610,puVar15);
                DAT_00171618 = DAT_00171618 + 1;
LAB_0004b55c:
                *(undefined4 *)(puVar15 + 5) = uVar4;
                *(undefined4 *)((long)puVar15 + 0x2c) = uVar5;
              }
              puVar19 = puVar19 + 9;
            } while (puVar19 != puVar1);
          }
          DAT_001706e0 = (long)puStack_d8 - (long)local_e0 >> 3;
          FUN_000424f8(&local_a0);
          DAT_001706e8 = puStack_98;
          FUN_0003eba0(&local_a0);
          DAT_00170720 = uStack_88;
          _DAT_00170718 = local_90;
          puRam0000000000170710 = puStack_98;
          _DAT_00170708 = local_a0;
          uRam0000000000170730 = uStack_78;
          _DAT_00170728 = local_80;
          DAT_001706da = DAT_001706d0;
          DAT_001706d8 = DAT_001706d8 & 0xff;
          std::string::assign(&DAT_001706f0);
          DAT_001706d8 = DAT_001706d8 & 0xff00;
          if (local_e0 != (ulong *)0x0) {
            puStack_d8 = local_e0;
            operator_delete(local_e0,lStack_d0 - (long)local_e0);
          }
          if (local_c0 != (undefined8 *)0x0) {
            puStack_b8 = local_c0;
            operator_delete(local_c0,(long)local_b0 - (long)local_c0);
          }
        }
        else {
          DAT_001706e0 = DAT_00171618;
          FUN_000424f8(&local_a0,&DAT_00170678);
          DAT_001706e8 = puStack_98;
          DAT_001706da = DAT_001706d0;
          FUN_0003eba0(&local_a0);
          puRam0000000000170710 = puStack_98;
          _DAT_00170708 = local_a0;
          DAT_00170720 = uStack_88;
          _DAT_00170718 = local_90;
          uRam0000000000170730 = uStack_78;
          _DAT_00170728 = local_80;
          DAT_001706d8 = 0;
          std::string::assign(&DAT_001706f0);
        }
      }
    }
  }
  std::mutex::unlock();
  if (*(long *)PTR____stack_chk_guard_00168028 == local_70) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
LAB_0004b114:
  puVar1 = puVar19 + 8;
  uVar14 = *puVar19;
  puVar19 = puVar19 + 9;
  if ((char)*puVar1 != '\0' && uVar14 == uVar13) goto LAB_0004b1c8;
  goto joined_r0x0004b110;
LAB_0004b1c8:
  puVar16 = (undefined8 *)puVar17[1];
  if ((undefined8 *)puVar17[1] == (undefined8 *)0x0) {
    do {
      puVar15 = (undefined8 *)puVar17[2];
      bVar9 = puVar17 != (undefined8 *)*puVar15;
      puVar17 = puVar15;
    } while (bVar9);
  }
  else {
    do {
      puVar15 = puVar16;
      puVar16 = (undefined8 *)*puVar15;
    } while ((undefined8 *)*puVar15 != (undefined8 *)0x0);
  }
LAB_0004b0c0:
  puVar17 = puVar15;
  if ((undefined8 **)puVar15 == &DAT_00171610) goto LAB_0004b1f8;
  goto LAB_0004b0c8;
}

