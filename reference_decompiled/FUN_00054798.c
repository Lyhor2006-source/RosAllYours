
void FUN_00054798(undefined8 param_1,undefined8 param_2,long param_3,long *param_4,byte *param_5,
                 byte param_6)

{
  undefined4 uVar1;
  undefined4 uVar2;
  char *pcVar3;
  int iVar4;
  byte bVar5;
  float fVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  int iVar10;
  undefined8 uVar11;
  ulong uVar12;
  long lVar13;
  undefined8 *puVar14;
  long lVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  undefined8 uVar23;
  float fVar24;
  float fVar25;
  undefined4 uVar26;
  undefined8 *in_stack_fffffffffffffde0;
  int local_1f4;
  float local_1e8;
  float fStack_1e4;
  undefined1 local_1e0;
  byte local_1df;
  undefined1 local_1de;
  float local_1dc;
  undefined8 local_1d8;
  undefined8 local_1d0;
  undefined8 local_1c8;
  float local_1c0;
  float fStack_1bc;
  undefined7 local_1b0;
  char cStack_1a9;
  long local_140 [17];
  long local_b8;
  
  local_b8 = *(long *)PTR____stack_chk_guard_00168028;
  if (param_3 == 0) {
    uVar11 = 0;
  }
  else {
    fVar20 = (float)param_1;
    fVar19 = (float)param_2;
    if ((((uint)fVar20 >> 0x17 & 0xff) < 0xff) && (((uint)fVar19 >> 0x17 & 0xff) < 0xff)) {
      bVar7 = true;
      if ((32.0 <= fVar20) && (bVar7 = false, !NAN(fVar19))) {
        bVar7 = fVar19 < 32.0;
      }
      if (!bVar7) {
        uVar11 = 0;
        if ((*param_5 & 1) != 0) {
          fVar16 = fVar19 / 720.0;
          fVar17 = 1.35;
          if (fVar16 <= 1.35) {
            fVar17 = fVar16;
          }
          fVar21 = 0.85;
          if (0.85 <= fVar16) {
            fVar21 = fVar17;
          }
          local_1d8 = 0;
          local_1de = 0;
          local_1e0 = 0;
          local_1df = param_5[5];
          iVar4 = *(int *)(param_5 + 0xc);
          if (iVar4 == 3) {
            fVar17 = *(float *)(param_5 + 0x10);
            fStack_1e4 = 8.0;
            if ((8.0 <= fVar17) && (fStack_1e4 = fVar19 + -8.0, fVar17 <= fVar19 + -8.0)) {
              fStack_1e4 = fVar17;
            }
          }
          else {
            fVar17 = fVar19 * 0.5;
            if (iVar4 != 1) {
              fVar17 = fVar19 + -8.0;
            }
            fStack_1e4 = 8.0;
            if (iVar4 != 0) {
              fStack_1e4 = fVar17;
            }
          }
          local_1e8 = fVar20 * 0.5;
          local_140[0xd] = 0;
          local_140[0xc] = 0;
          local_140[0xf] = 0;
          local_140[0xe] = 0;
          local_140[9] = 0;
          local_140[8] = 0;
          local_140[0xb] = 0;
          local_140[10] = 0;
          local_140[5] = 0;
          local_140[4] = 0;
          local_140[7] = 0;
          local_140[6] = 0;
          local_140[1] = 0;
          local_140[0] = 0;
          local_140[3] = 0;
          local_140[2] = 0;
          local_1dc = fVar21;
          FUN_00019564(0,0,param_1,param_2,param_3,1);
          lVar15 = *param_4;
          lVar13 = param_4[1];
          if (lVar15 == lVar13) {
            iVar4 = 0;
            local_1f4 = 0;
          }
          else {
            local_1f4 = 0;
            iVar4 = 0;
            fVar17 = fVar19 * 4.0;
            fVar21 = fVar21 * 12.0;
            do {
              uVar26 = SUB84(in_stack_fffffffffffffde0,0);
              fVar22 = *(float *)(lVar15 + 0xf0);
              fVar16 = ABS(fVar22);
              if ((fVar16 != INFINITY &&
                  ((uint)fVar16 < 0x7f800000 && (-1 < (int)fVar22 || 0x7ffffe < (int)fVar16 - 1U)))
                  && (-1 < (int)fVar22 || 0x7e < (int)fVar16 - 0x800000U >> 0x18)) {
                if (*(char *)(lVar15 + 0x108) == '\0') {
                  if (*(int *)(lVar15 + 0xf8) != 0) {
                    bVar5 = *(byte *)(lVar15 + 0x109);
                    iVar4 = iVar4 + (uint)bVar5;
                    local_1f4 = local_1f4 + (bVar5 ^ 1);
                    if (*(char *)(lVar15 + 0x10b) != '\0') {
                      puVar14 = (undefined8 *)(lVar15 + 0x20);
                      fVar16 = *(float *)(lVar15 + 0x24);
                      fVar25 = (float)*(undefined8 *)(lVar15 + 0x28);
                      fVar24 = (float)((ulong)*(undefined8 *)(lVar15 + 0x28) >> 0x20);
                      fVar18 = ABS(fVar16 - fVar24);
                      bVar7 = false;
                      bVar8 = false;
                      bVar9 = false;
                      if (CONCAT26(-(ushort)(0xfeffffff < (uint)((int)fVar24 * 2)),
                                   CONCAT24(-(ushort)(0xfeffffff < (uint)((int)fVar25 * 2)),
                                            CONCAT22(-(ushort)(0xfeffffff <
                                                              (uint)((int)((ulong)*puVar14 >> 0x20)
                                                                    * 2)),
                                                     -(ushort)(0xfeffffff <
                                                              (uint)((int)*puVar14 * 2))))) == 0) {
                        bVar7 = false;
                        bVar8 = false;
                        bVar9 = true;
                        if (!NAN(fVar18) && !NAN(fVar17)) {
                          bVar7 = fVar18 < fVar17;
                          bVar8 = fVar18 == fVar17;
                          bVar9 = false;
                        }
                      }
                      if (bVar8 || bVar7 != bVar9) {
                        if (fVar18 <= 4.0) {
                          fVar18 = 4.0;
                        }
                        fVar6 = fVar18 * 0.48;
                        if (fVar18 * 0.48 <= 3.0) {
                          fVar6 = 3.0;
                        }
                        if (fVar16 <= fVar24) {
                          fVar16 = fVar24;
                        }
                        fVar24 = fVar25 - fVar6 * 0.5;
                        fVar25 = fVar25 + fVar6 * 0.5;
                        bVar7 = false;
                        bVar8 = true;
                        if (0.0 <= fVar25) {
                          bVar7 = false;
                          bVar8 = true;
                          if (!NAN(fVar24) && !NAN(fVar20)) {
                            bVar7 = fVar24 == fVar20;
                            bVar8 = fVar20 <= fVar24;
                          }
                        }
                        if (!bVar8 || bVar7) {
                          fVar18 = fVar16 - fVar18;
                          bVar7 = false;
                          bVar8 = true;
                          if (0.0 <= fVar16) {
                            bVar7 = false;
                            bVar8 = true;
                            if (!NAN(fVar18) && !NAN(fVar19)) {
                              bVar7 = fVar18 == fVar19;
                              bVar8 = fVar19 <= fVar18;
                            }
                          }
                          if (!bVar8 || bVar7) {
                            uVar1 = 0xffffdf55;
                            if (*(int *)(lVar15 + 0x104) != 0) {
                              uVar1 = 0xff66d1ff;
                            }
                            uVar2 = 0xff5540ff;
                            if (*(int *)(lVar15 + 0x104) != 1) {
                              uVar2 = uVar1;
                            }
                            uVar1 = 0xffb0ed63;
                            if (bVar5 == 0) {
                              uVar1 = uVar2;
                            }
                            uVar2 = 0xff47b3ff;
                            if (*(char *)(lVar15 + 0x10a) == '\0') {
                              uVar2 = uVar1;
                            }
                            if (param_5[1] != 0) {
                              FUN_00056510(fVar24,fVar18,fVar25,fVar16,param_3,uVar2,
                                           *(int *)(param_5 + 0x14) == 1);
                            }
                            if (param_5[8] != 0) {
                              FUN_0001b7f8(0x404ccccd,param_3,&local_1e8,puVar14,0xdc000000);
                              FUN_0001b7f8(0x3fc00000,param_3,&local_1e8,puVar14,uVar2);
                            }
                            uVar12 = *(ulong *)(lVar15 + 0x10);
                            if ((*(byte *)(lVar15 + 0x1f) & 0x80) == 0) {
                              uVar12 = (ulong)*(byte *)(lVar15 + 0x1f);
                            }
                            if (uVar12 == 0) {
                              bVar7 = *(char *)(lVar15 + 0x109) == '\0';
                              pcVar3 = "AI";
                              if (bVar7) {
                                pcVar3 = "Enemy";
                              }
                              uVar12 = 2;
                              if (bVar7) {
                                uVar12 = 5;
                              }
                              cStack_1a9 = (char)uVar12;
                              _memcpy(&local_1c0,pcVar3,uVar12);
                              *(undefined1 *)((ulong)&local_1c0 | uVar12) = 0;
                            }
                            else {
                              std::string::string((string *)&local_1c0,(string *)(lVar15 + 8));
                            }
                            in_stack_fffffffffffffde0 =
                                 (undefined8 *)
                                 CONCAT71((int7)(CONCAT44(uVar2,uVar26) >> 8),param_5[4]);
                            FUN_00056848(param_1,param_2,fVar24,fVar18,fVar25,fVar16,
                                         *(undefined4 *)(lVar15 + 0xf0),param_3,&local_1c0,
                                         *(undefined4 *)(lVar15 + 0xf8),
                                         *(undefined4 *)(lVar15 + 0xfc),
                                         *(undefined1 *)(lVar15 + 0x109),
                                         *(undefined1 *)(lVar15 + 0x10a),param_5[3],param_5[2],
                                         in_stack_fffffffffffffde0);
                            if (cStack_1a9 < '\0') {
                              operator_delete((void *)CONCAT44(fStack_1bc,local_1c0),
                                              CONCAT17(cStack_1a9,local_1b0) & 0x7fffffffffffffff);
                            }
                            goto LAB_000549a8;
                          }
                        }
                      }
                    }
                    if ((param_5[5] != 0) && ((*(uint *)(lVar15 + 0xf4) >> 0x17 & 0xff) < 0xff)) {
                      fVar16 = (float)_fmodf(*(uint *)(lVar15 + 0xf4),0x40c90fdb);
                      fVar16 = (float)_fmodf(fVar16 + 6.2831855,0x40c90fdb);
                      uVar12 = (ulong)((fVar16 / 6.2831855) * 16.0);
                      if (0xe < uVar12) {
                        uVar12 = 0xf;
                      }
                      if ((local_140[uVar12] == 0) ||
                         (fVar22 < *(float *)(local_140[uVar12] + 0xf0))) {
                        local_140[uVar12] = lVar15;
                      }
                    }
                  }
                }
                else if (((param_5[7] != 0) && (*(char *)(lVar15 + 0x10b) != '\0')) &&
                        ((*(uint *)(lVar15 + 0x24) >> 0x17 & 0xff) < 0xff &&
                         (*(uint *)(lVar15 + 0x20) >> 0x17 & 0xff) < 0xff)) {
                  in_stack_fffffffffffffde0 = *(undefined8 **)(lVar15 + 8);
                  if (-1 < *(char *)(lVar15 + 0x1f)) {
                    in_stack_fffffffffffffde0 = (undefined8 *)(lVar15 + 8);
                  }
                  iVar10 = _snprintf((char *)&local_1c0,0x80,"%s  %.0fm");
                  uVar23 = *(undefined8 *)(lVar15 + 0x20);
                  uVar11 = FUN_00013d48(iVar10);
                  fVar22 = 3.4028235e+38;
                  fVar16 = (float)FUN_00024794(fVar21,0x7f7fffff,0,uVar11,&local_1c0,0,0);
                  fVar16 = (float)uVar23 + fVar16 * -0.5;
                  fVar22 = (float)((ulong)uVar23 >> 0x20) + fVar22 * -0.5;
                  local_1c8 = CONCAT44(fVar22,fVar16);
                  uVar11 = FUN_00013d48();
                  uVar23 = NEON_fmov(0x3f800000,4);
                  local_1d0 = CONCAT44(fVar22 + (float)((ulong)uVar23 >> 0x20),
                                       fVar16 + (float)uVar23);
                  FUN_0001c354(fVar21,0,param_3,uVar11,&local_1d0,0xc8000000,&local_1c0,0,0);
                  uVar11 = FUN_00013d48();
                  FUN_0001c354(fVar21,0,param_3,uVar11,&local_1c8,0xff41cdff,&local_1c0,0,0);
                }
              }
LAB_000549a8:
              lVar15 = lVar15 + 0x110;
            } while (lVar15 != lVar13);
          }
          lVar15 = 0;
          do {
            lVar13 = *(long *)((long)local_140 + lVar15);
            if (lVar13 != 0) {
              iVar10 = *(int *)(lVar13 + 0x104);
              uVar26 = 0xffffdf55;
              if (iVar10 != 0) {
                uVar26 = 0xff66d1ff;
              }
              uVar1 = 0xff5540ff;
              if (iVar10 != 1) {
                uVar1 = uVar26;
              }
              uVar26 = 0xffb0ed63;
              if (*(char *)(lVar13 + 0x109) == '\0') {
                uVar26 = uVar1;
              }
              uVar1 = 0xff47b3ff;
              if (*(char *)(lVar13 + 0x10a) == '\0') {
                uVar1 = uVar26;
              }
              FUN_0005713c(param_1,param_2,*(undefined4 *)(lVar13 + 0xf4),param_3,&local_1e0,
                           iVar10 == 1,*(char *)(lVar13 + 0x109),*(char *)(lVar13 + 0x10a),uVar1);
            }
            lVar15 = lVar15 + 8;
          } while (lVar15 != 0x80);
          if (((param_5[8] & 1) != 0) && (*(int *)(param_5 + 0xc) == 3)) {
            local_1c0 = local_1e8 + -15.0;
            fStack_1bc = fStack_1e4;
            local_1c8 = CONCAT44(fStack_1e4,local_1e8 + 15.0);
            FUN_0001b7f8(0x40000000,param_3,&local_1c0,&local_1c8,0xc8f5e6dc);
          }
          if (((param_6 | param_5[6] ^ 0xff) & 1) == 0) {
            FUN_00057368(param_1,param_2,param_3,local_1f4,iVar4);
          }
          FUN_00019678(param_3);
          uVar11 = CONCAT44(iVar4,local_1f4);
        }
        goto LAB_00054ec4;
      }
    }
    uVar11 = 0;
  }
LAB_00054ec4:
  if (*(long *)PTR____stack_chk_guard_00168028 != local_b8) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail(uVar11);
  }
  return;
}

