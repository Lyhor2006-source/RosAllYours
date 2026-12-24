
void FUN_00046318(long *param_1,long param_2,long param_3,ulong param_4,ulong param_5)

{
  long *plVar1;
  uint *puVar2;
  uint uVar3;
  undefined8 *puVar4;
  void *pvVar5;
  undefined8 uVar6;
  ulong extraout_x1;
  size_t sVar7;
  ulong uVar8;
  ulong uVar9;
  long *plVar10;
  ulong *puVar11;
  undefined8 *puVar12;
  undefined8 *puVar13;
  ulong uVar14;
  long lVar15;
  ulong uVar16;
  ulong *puVar17;
  long lVar18;
  ulong uVar19;
  undefined8 *puVar20;
  ulong uVar21;
  ulong uVar22;
  ulong uVar23;
  ulong uVar24;
  long lVar25;
  undefined8 *puVar26;
  bool bVar27;
  undefined8 *puVar28;
  undefined8 *puVar29;
  void *pvVar30;
  undefined8 *puVar31;
  undefined8 *puVar32;
  float fVar33;
  double dVar34;
  undefined8 uVar35;
  undefined8 uVar36;
  undefined8 uVar37;
  undefined8 *local_d0;
  undefined8 *local_c8;
  undefined8 *local_c0;
  undefined8 *puStack_b8;
  undefined8 *local_b0;
  void *local_a8;
  void *local_a0;
  long local_98;
  long local_90;
  
  local_90 = *(long *)PTR____stack_chk_guard_00168028;
  if (param_3 != 0) {
    uVar14 = (ulong)(uint)-(int)param_2 & 3;
    uVar8 = (ulong)(uint)-(int)param_2 & 3 | 4;
    if (uVar8 <= param_4 && uVar14 < param_5) {
      do {
        uVar9 = uVar8;
        uVar8 = uVar14 + param_2;
LAB_000463d0:
        lVar25 = *param_1;
        while (plVar10 = (long *)(lVar25 + 0x28), *plVar10 != 0) {
          puVar12 = *(undefined8 **)(lVar25 + 8);
          plVar1 = (long *)(puVar12[*(ulong *)(lVar25 + 0x20) >> 8] +
                           (*(ulong *)(lVar25 + 0x20) & 0xff) * 0x10);
          if (uVar8 - *plVar1 <= *(ulong *)param_1[2]) break;
          lVar15 = plVar1[1];
          *(long *)(*(long *)param_1[1] + lVar15 * 8) =
               *(long *)(*(long *)param_1[1] + lVar15 * 8) + -1;
          *plVar10 = *plVar10 + -1;
          uVar16 = *(long *)(lVar25 + 0x20) + 1;
          *(ulong *)(lVar25 + 0x20) = uVar16;
          if (0x1ff < uVar16) goto code_r0x00046444;
        }
        plVar10 = *(long **)param_1[3];
        if (plVar10 == (long *)0x0) goto LAB_000464c0;
        lVar25 = plVar10[1] - *plVar10;
        if (lVar25 == 0) goto LAB_0004720c;
        uVar16 = lVar25 >> 3;
        puVar11 = (ulong *)*plVar10;
        do {
          uVar19 = uVar16 >> 1;
          puVar17 = puVar11 + uVar19 + 1;
          uVar16 = uVar16 + ~uVar19;
          if (uVar8 <= puVar11[uVar19]) {
            puVar17 = puVar11;
            uVar16 = uVar19;
          }
          puVar11 = puVar17;
        } while (uVar16 != 0);
        if ((puVar17 != (ulong *)plVar10[1]) && (*puVar17 <= uVar8)) {
LAB_000464c0:
          lVar25 = *(long *)param_1[4];
          if (((long *)param_1[4])[1] != lVar25) {
            uVar16 = 0;
            bVar27 = false;
            do {
              puVar2 = (uint *)(lVar25 + uVar16 * 0x10);
              uVar3 = *puVar2;
              uVar19 = 8;
              if ((uVar3 & 0xfffffffe) != 2) {
                uVar19 = 4;
              }
              if (uVar19 + uVar14 <= param_4) {
                if ((int)uVar3 < 2) {
                  if (uVar3 == 0) {
                    if (*(uint *)(param_3 + uVar14) == puVar2[2]) goto LAB_00046600;
                  }
                  else if (uVar3 == 1) {
                    fVar33 = (float)puVar2[2];
                    if (ABS(fVar33) < 1e-30) {
                      if ((*(float *)(param_3 + uVar14) == fVar33) ||
                         ((((uint)*(float *)(param_3 + uVar14) | (uint)fVar33) & 0x7fffffff) == 0))
                      goto LAB_00046600;
                    }
                    else if ((((uint)*(float *)(param_3 + uVar14) >> 0x17 & 0xff) < 0xff) &&
                            (ABS(*(float *)(param_3 + uVar14) - fVar33) <= 1e-05))
                    goto LAB_00046600;
                  }
                }
                else if (uVar3 == 2) {
                  dVar34 = *(double *)(puVar2 + 2);
                  if (1e-30 <= ABS(dVar34)) {
                    if ((((ulong)*(double *)(param_3 + uVar14) >> 0x34 & 0x7ff) < 0x7ff) &&
                       (ABS(*(double *)(param_3 + uVar14) - dVar34) <= 1e-06)) goto LAB_00046600;
                  }
                  else if ((*(double *)(param_3 + uVar14) == dVar34) ||
                          ((((ulong)*(double *)(param_3 + uVar14) | (ulong)dVar34) &
                           0x7fffffffffffffff) == 0)) {
LAB_00046600:
                    if (!CARRY8(uVar19,uVar8)) {
                      std::mutex::lock();
                      if (DAT_0016f9c0 != DAT_0016f9c8) {
                        puVar11 = DAT_0016f9c0;
                        do {
                          if ((uVar8 < puVar11[1]) && (*puVar11 < uVar19 + uVar8)) {
                            std::mutex::unlock();
                            goto LAB_00046550;
                          }
                          puVar11 = puVar11 + 2;
                        } while (puVar11 != DAT_0016f9c8);
                      }
                      std::mutex::unlock();
                      puVar28 = (undefined8 *)*param_1;
                      puVar12 = (undefined8 *)puVar28[1];
                      puVar32 = (undefined8 *)puVar28[2];
                      uVar19 = (long)puVar32 - (long)puVar12;
                      lVar25 = 0;
                      if (uVar19 != 0) {
                        lVar25 = ((long)puVar32 - (long)puVar12) * 0x20 + -1;
                      }
                      uVar23 = puVar28[4];
                      if (lVar25 == puVar28[5] + uVar23) {
                        if (uVar23 < 0x100) {
                          puVar26 = puVar28 + 3;
                          puVar29 = (undefined8 *)*puVar26;
                          puVar31 = (undefined8 *)*puVar28;
                          if (uVar19 < (ulong)((long)puVar29 - (long)puVar31)) {
                            pvVar30 = operator_new(0x1000);
                            if (puVar29 != puVar32) {
                              *puVar32 = pvVar30;
                              puVar28[2] = puVar32 + 1;
                              goto LAB_00046508;
                            }
                            if (puVar12 == puVar31) {
                              uVar23 = (long)puVar29 - (long)puVar12 >> 2;
                              if (puVar32 == puVar12) {
                                uVar23 = 1;
                              }
                              if (uVar23 >> 0x3d != 0) goto LAB_00047320;
                              uVar21 = uVar23 + 3 >> 2;
                              pvVar5 = operator_new(uVar23 * 8);
                              puVar13 = (undefined8 *)((long)pvVar5 + uVar21 * 8);
                              puVar26 = puVar13;
                              if ((long)puVar32 - (long)puVar12 != 0) {
                                puVar26 = (undefined8 *)((long)puVar13 + uVar19);
                                uVar19 = ((long)puVar32 - (long)puVar12) - 8;
                                puVar32 = puVar13;
                                puVar4 = puVar12;
                                if ((0x17 < uVar19) &&
                                   ((long)puVar12 + (uVar21 * -8 - (long)pvVar5) <
                                    0xffffffffffffffe1)) {
                                  uVar19 = (uVar19 >> 3) + 1;
                                  uVar22 = uVar19 & 0x3ffffffffffffffc;
                                  puVar32 = puVar12 + 2;
                                  puVar4 = (undefined8 *)((long)pvVar5 + uVar21 * 8 + 0x10);
                                  uVar21 = uVar19 & 0x3ffffffffffffffc;
                                  do {
                                    uVar6 = puVar32[-2];
                                    uVar36 = puVar32[1];
                                    uVar35 = *puVar32;
                                    puVar4[-1] = puVar32[-1];
                                    puVar4[-2] = uVar6;
                                    puVar4[1] = uVar36;
                                    *puVar4 = uVar35;
                                    puVar32 = puVar32 + 4;
                                    puVar4 = puVar4 + 4;
                                    uVar21 = uVar21 - 4;
                                  } while (uVar21 != 0);
                                  puVar32 = puVar13 + uVar22;
                                  puVar4 = puVar12 + uVar22;
                                  if (uVar19 == uVar22) goto LAB_00046c00;
                                }
                                do {
                                  puVar20 = puVar32 + 1;
                                  *puVar32 = *puVar4;
                                  puVar32 = puVar20;
                                  puVar4 = puVar4 + 1;
                                } while (puVar20 != puVar26);
                              }
LAB_00046c00:
                              puVar32 = (undefined8 *)((long)pvVar5 + uVar23 * 8);
                              *puVar28 = pvVar5;
                              puVar28[1] = puVar13;
                              puVar28[2] = puVar26;
                              puVar28[3] = puVar32;
                              if (puVar12 != (undefined8 *)0x0) {
                                operator_delete(puVar31,(long)puVar29 - (long)puVar12);
                                puVar13 = (undefined8 *)puVar28[1];
                                puVar26 = (undefined8 *)puVar28[2];
                                puVar32 = (undefined8 *)puVar28[3];
                              }
                              puVar13[-1] = pvVar30;
                              puVar28[1] = puVar13;
                              if (puVar26 == puVar32) goto LAB_00046860;
                            }
                            else {
                              puVar12[-1] = pvVar30;
                              puVar13 = puVar12;
LAB_00046860:
                              puVar12 = (undefined8 *)*puVar28;
                              if (puVar13 < puVar12 || (long)puVar13 - (long)puVar12 == 0) {
                                uVar23 = (long)puVar32 - (long)puVar12;
                                uVar19 = (long)uVar23 >> 2;
                                if (uVar23 == 0) {
                                  uVar19 = 1;
                                }
                                if (uVar19 >> 0x3d != 0) {
LAB_00047320:
                    /* WARNING: Subroutine does not return */
                                  FUN_00044264();
                                }
                                pvVar5 = operator_new(uVar19 * 8);
                                puVar29 = (undefined8 *)((long)pvVar5 + (uVar19 >> 2) * 8);
                                lVar25 = (long)puVar32 - (long)puVar13;
                                puVar26 = puVar29;
                                if (lVar25 != 0) {
                                  puVar26 = (undefined8 *)((long)puVar29 + lVar25);
                                  puVar32 = puVar29;
                                  if ((0x17 < lVar25 - 8U) &&
                                     (lVar15 = (uVar19 >> 2) * 8,
                                     (ulong)((long)puVar13 - (long)(lVar15 + (long)pvVar5)) <
                                     0xffffffffffffffe1)) {
                                    uVar21 = (lVar25 - 8U >> 3) + 1;
                                    uVar24 = uVar21 & 0x3ffffffffffffffc;
                                    puVar32 = puVar13 + 2;
                                    puVar31 = (undefined8 *)((long)pvVar5 + lVar15 + 0x10);
                                    uVar22 = uVar21 & 0x3ffffffffffffffc;
                                    do {
                                      uVar6 = puVar32[-2];
                                      uVar36 = puVar32[1];
                                      uVar35 = *puVar32;
                                      puVar31[-1] = puVar32[-1];
                                      puVar31[-2] = uVar6;
                                      puVar31[1] = uVar36;
                                      *puVar31 = uVar35;
                                      puVar32 = puVar32 + 4;
                                      puVar31 = puVar31 + 4;
                                      uVar22 = uVar22 - 4;
                                    } while (uVar22 != 0);
                                    puVar32 = puVar29 + uVar24;
                                    puVar13 = puVar13 + uVar24;
                                    if (uVar21 == uVar24) goto LAB_00046b0c;
                                  }
                                  do {
                                    puVar31 = puVar32 + 1;
                                    *puVar32 = *puVar13;
                                    puVar32 = puVar31;
                                    puVar13 = puVar13 + 1;
                                  } while (puVar31 != puVar26);
                                }
LAB_00046b0c:
                                *puVar28 = pvVar5;
                                puVar28[1] = puVar29;
                                puVar28[2] = puVar26;
                                puVar28[3] = (void *)((long)pvVar5 + uVar19 * 8);
                                if (puVar12 != (undefined8 *)0x0) {
                                  operator_delete(puVar12,uVar23);
                                  puVar26 = (undefined8 *)puVar28[2];
                                }
                              }
                              else {
                                lVar25 = ((long)puVar13 - (long)puVar12 >> 3) + 1;
                                uVar19 = (ulong)(lVar25 - (lVar25 >> 0x3f)) >> 1;
                                _memmove(puVar13 + -uVar19,puVar13,(long)puVar32 - (long)puVar13);
                                puVar26 = puVar32 + -uVar19;
                                puVar28[1] = puVar28[1] + uVar19 * -8;
                              }
                            }
                            *puVar26 = pvVar30;
                            puVar28[2] = puVar26 + 1;
                          }
                          else {
                            uVar23 = (long)puVar29 - (long)puVar31 >> 2;
                            if (puVar29 == puVar31) {
                              uVar23 = 1;
                            }
                            local_b0 = puVar26;
                            if (uVar23 >> 0x3d != 0) goto LAB_00047320;
                            puVar31 = operator_new(uVar23 * 8);
                            puVar29 = (undefined8 *)((long)puVar31 + uVar19);
                            puStack_b8 = puVar31 + uVar23;
                            puVar26 = puVar31 + uVar23;
                            local_d0 = puVar31;
                            local_c8 = puVar29;
                            local_c0 = puVar29;
                            pvVar30 = operator_new(0x1000);
                            if (uVar19 == uVar23 * 8) {
                              if (puVar32 == puVar12) {
                                puVar29 = operator_new(8);
                                puVar26 = puVar29 + 1;
                                operator_delete(puVar31,uVar19);
                                puVar12 = (undefined8 *)puVar28[1];
                                puVar32 = (undefined8 *)puVar28[2];
                                puVar31 = puVar29;
                              }
                              else {
                                lVar25 = ((long)uVar19 >> 3) + 1;
                                puVar29 = puVar29 + -((ulong)(lVar25 - (lVar25 >> 0x3f)) >> 1);
                              }
                            }
                            puVar13 = puVar29 + 1;
                            *puVar29 = pvVar30;
                            if (puVar32 != puVar12) {
                              do {
                                puVar12 = puVar29;
                                if (puVar29 == puVar31) {
                                  if (puVar13 < puVar26) {
                                    lVar25 = ((long)puVar26 - (long)puVar13 >> 3) + 1;
                                    puVar12 = puVar13 + ((ulong)(lVar25 - (lVar25 >> 0x3f)) >> 1);
                                    sVar7 = (long)puVar13 - (long)puVar29;
                                    puVar13 = puVar12;
                                    if (sVar7 != 0) {
                                      _memmove((void *)((long)puVar12 - sVar7),puVar29,sVar7);
                                      puVar12 = (undefined8 *)((long)puVar12 - sVar7);
                                    }
                                  }
                                  else {
                                    uVar23 = (long)puVar26 - (long)puVar29;
                                    uVar19 = (long)uVar23 >> 2;
                                    if (uVar23 == 0) {
                                      uVar19 = 1;
                                    }
                                    if (uVar19 >> 0x3d != 0) {
                                      local_d0 = puVar31;
                                      local_c8 = puVar29;
                                      local_c0 = puVar13;
                                      puStack_b8 = puVar26;
                    /* WARNING: Subroutine does not return */
                                      FUN_00044264();
                                    }
                                    puVar4 = operator_new(uVar19 << 3);
                                    uVar21 = uVar19 + 3 >> 2;
                                    puVar12 = puVar4 + uVar21;
                                    lVar25 = (long)puVar13 - (long)puVar29;
                                    puVar13 = puVar12;
                                    if (lVar25 != 0) {
                                      puVar13 = (undefined8 *)((long)puVar12 + lVar25);
                                      puVar26 = puVar12;
                                      if ((0x17 < lVar25 - 8U) &&
                                         ((long)puVar29 + (uVar21 * -8 - (long)puVar4) <
                                          0xffffffffffffffe1)) {
                                        uVar22 = (lVar25 - 8U >> 3) + 1;
                                        uVar24 = uVar22 & 0x3ffffffffffffffc;
                                        puVar26 = puVar29 + 2;
                                        puVar20 = puVar4 + uVar21 + 2;
                                        uVar21 = uVar22 & 0x3ffffffffffffffc;
                                        do {
                                          uVar6 = puVar26[-2];
                                          uVar36 = puVar26[1];
                                          uVar35 = *puVar26;
                                          puVar20[-1] = puVar26[-1];
                                          puVar20[-2] = uVar6;
                                          puVar20[1] = uVar36;
                                          *puVar20 = uVar35;
                                          puVar26 = puVar26 + 4;
                                          puVar20 = puVar20 + 4;
                                          uVar21 = uVar21 - 4;
                                        } while (uVar21 != 0);
                                        puVar26 = puVar12 + uVar24;
                                        puVar29 = puVar29 + uVar24;
                                        if (uVar22 == uVar24) goto LAB_00046a30;
                                      }
                                      do {
                                        puVar20 = puVar26 + 1;
                                        *puVar26 = *puVar29;
                                        puVar26 = puVar20;
                                        puVar29 = puVar29 + 1;
                                      } while (puVar20 != puVar13);
                                    }
LAB_00046a30:
                                    puVar26 = puVar4 + uVar19;
                                    operator_delete(puVar31,uVar23);
                                    puVar31 = puVar4;
                                  }
                                }
                                puVar32 = puVar32 + -1;
                                puVar29 = puVar12 + -1;
                                *puVar29 = *puVar32;
                              } while (puVar32 != (undefined8 *)puVar28[1]);
                            }
                            pvVar30 = (void *)*puVar28;
                            *puVar28 = puVar31;
                            puVar28[1] = puVar29;
                            lVar25 = puVar28[3];
                            puVar28[2] = puVar13;
                            puVar28[3] = puVar26;
                            if (pvVar30 != (void *)0x0) {
                              operator_delete(pvVar30,lVar25 - (long)pvVar30);
                            }
                          }
                        }
                        else {
                          puVar28[4] = uVar23 - 0x100;
                          puVar26 = puVar12 + 1;
                          uVar6 = *puVar12;
                          puVar28[1] = puVar26;
                          if (puVar32 == (undefined8 *)puVar28[3]) {
                            puVar29 = (undefined8 *)*puVar28;
                            if (puVar26 < puVar29 || (long)puVar26 - (long)puVar29 == 0) {
                              uVar21 = (long)puVar32 - (long)puVar29;
                              uVar23 = (long)uVar21 >> 2;
                              if (uVar21 == 0) {
                                uVar23 = 1;
                              }
                              if (uVar23 >> 0x3d != 0) goto LAB_00047320;
                              pvVar30 = operator_new(uVar23 * 8);
                              puVar31 = (undefined8 *)((long)pvVar30 + (uVar23 >> 2) * 8);
                              puVar13 = puVar31;
                              if ((long)puVar32 - (long)puVar26 != 0) {
                                puVar13 = (undefined8 *)
                                          ((long)puVar31 + ((long)puVar32 - (long)puVar26));
                                puVar32 = puVar31;
                                if ((0x27 < uVar19 - 0x10) &&
                                   (pvVar5 = (void *)((long)pvVar30 + (uVar23 >> 2) * 8),
                                   (ulong)((long)puVar12 + (8 - (long)pvVar5)) < 0xffffffffffffffe1)
                                   ) {
                                  uVar19 = (uVar19 - 0x10 >> 3) + 1;
                                  uVar24 = uVar19 & 0x3ffffffffffffffc;
                                  puVar26 = puVar26 + uVar24;
                                  puVar12 = puVar12 + 3;
                                  puVar32 = (undefined8 *)((long)pvVar5 + 0x10);
                                  uVar22 = uVar19 & 0x3ffffffffffffffc;
                                  do {
                                    uVar35 = puVar12[-2];
                                    uVar37 = puVar12[1];
                                    uVar36 = *puVar12;
                                    puVar32[-1] = puVar12[-1];
                                    puVar32[-2] = uVar35;
                                    puVar32[1] = uVar37;
                                    *puVar32 = uVar36;
                                    puVar12 = puVar12 + 4;
                                    puVar32 = puVar32 + 4;
                                    uVar22 = uVar22 - 4;
                                  } while (uVar22 != 0);
                                  puVar32 = puVar31 + uVar24;
                                  if (uVar19 == uVar24) goto LAB_00046cc8;
                                }
                                do {
                                  puVar12 = puVar32 + 1;
                                  *puVar32 = *puVar26;
                                  puVar32 = puVar12;
                                  puVar26 = puVar26 + 1;
                                } while (puVar12 != puVar13);
                              }
LAB_00046cc8:
                              *puVar28 = pvVar30;
                              puVar28[1] = puVar31;
                              puVar28[2] = puVar13;
                              puVar28[3] = (void *)((long)pvVar30 + uVar23 * 8);
                              operator_delete(puVar29,uVar21);
                              puVar32 = (undefined8 *)puVar28[2];
                            }
                            else {
                              lVar25 = ((long)puVar26 - (long)puVar29 >> 3) + 1;
                              uVar19 = (ulong)(lVar25 - (lVar25 >> 0x3f)) >> 1;
                              _memmove(puVar26 + -uVar19,puVar26,(long)puVar32 - (long)puVar26);
                              puVar32 = puVar32 + -uVar19;
                              puVar28[1] = puVar28[1] + uVar19 * -8;
                            }
                          }
                          *puVar32 = uVar6;
                          puVar28[2] = puVar32 + 1;
                        }
                      }
LAB_00046508:
                      puVar11 = (ulong *)(*(long *)(puVar28[1] +
                                                   ((ulong)(puVar28[5] + puVar28[4]) >> 8) * 8) +
                                         (puVar28[5] + puVar28[4] & 0xff) * 0x10);
                      *puVar11 = uVar8;
                      puVar11[1] = uVar16;
                      puVar28[5] = puVar28[5] + 1;
                      *(long *)(*(long *)param_1[1] + uVar16 * 8) =
                           *(long *)(*(long *)param_1[1] + uVar16 * 8) + 1;
                      bVar27 = true;
                    }
                  }
                }
                else if ((uVar3 == 3) && (*(long *)(param_3 + uVar14) == *(long *)(puVar2 + 2)))
                goto LAB_00046600;
              }
LAB_00046550:
              uVar16 = uVar16 + 1;
              lVar25 = *(long *)param_1[4];
            } while (uVar16 < (ulong)(((long *)param_1[4])[1] - lVar25 >> 4));
            if (bVar27) {
              puVar12 = (undefined8 *)param_1[5];
              puVar11 = *(ulong **)*puVar12;
              lVar25 = ((long *)*puVar12)[1] - (long)puVar11;
              if (lVar25 != 0) {
                lVar25 = lVar25 >> 3;
                puVar17 = *(ulong **)puVar12[1];
                do {
                  if (*puVar17 < *puVar11) goto LAB_000471f0;
                  lVar25 = lVar25 + -1;
                  puVar11 = puVar11 + 1;
                  puVar17 = puVar17 + 1;
                } while (lVar25 != 0);
              }
              local_d0 = (undefined8 *)0x0;
              local_c8 = (undefined8 *)0x0;
              local_c0 = (undefined8 *)0x0;
              local_a0 = (void *)0x0;
              local_98 = 0;
              local_a8 = (void *)0x0;
              lVar25 = puVar12[3];
              if (*(char *)puVar12[2] == '\0') {
LAB_00047028:
                if (*(long *)(lVar25 + 0x28) != 0) {
                  uVar8 = 0;
                  do {
                    puVar11 = *(ulong **)puVar12[5];
                    puVar17 = (ulong *)((long *)puVar12[5])[1];
                    if (puVar11 != puVar17) {
                      do {
                        uVar16 = *puVar11;
                        uVar14 = *(long *)(puVar12[3] + 0x20) + uVar8;
                        lVar25 = *(long *)(*(long *)(puVar12[3] + 8) + (uVar14 >> 8) * 8) +
                                 (uVar14 & 0xff) * 0x10;
                        if ((*(long *)(lVar25 + 8) == *(long *)(*(long *)puVar12[4] + uVar16 * 8))
                           && (((*(char *)puVar12[2] == '\0' ||
                                ((uVar16 <= (ulong)local_d0[uVar8] &&
                                 (*(ulong *)((long)local_a8 + uVar8 * 8) <= uVar16 + 1)))) &&
                               (FUN_00045f30(puVar12[6],lVar25,lVar25), (extraout_x1 & 1) != 0)))) {
                          puVar26 = (undefined8 *)puVar12[7];
                          uVar14 = *(long *)(puVar12[3] + 0x20) + uVar8;
                          puVar32 = (undefined8 *)
                                    (*(long *)(*(long *)(puVar12[3] + 8) + (uVar14 >> 8) * 8) +
                                    (uVar14 & 0xff) * 0x10);
                          puVar28 = (undefined8 *)puVar26[1];
                          if (puVar28 == (undefined8 *)puVar26[2]) {
                            pvVar30 = (void *)*puVar26;
                            uVar16 = (long)puVar28 - (long)pvVar30;
                            uVar14 = ((long)uVar16 >> 3) + 1;
                            if (uVar14 >> 0x3d != 0) {
                    /* WARNING: Subroutine does not return */
                              FUN_00045dfc(puVar26);
                            }
                            uVar19 = (long)uVar16 >> 2;
                            if ((ulong)((long)uVar16 >> 2) <= uVar14) {
                              uVar19 = uVar14;
                            }
                            if (0x7ffffffffffffff7 < uVar16) {
                              uVar19 = 0x1fffffffffffffff;
                            }
                            if (uVar19 >> 0x3d != 0) {
                    /* WARNING: Subroutine does not return */
                              FUN_00044264();
                            }
                            pvVar5 = operator_new(uVar19 << 3);
                            puVar28 = (undefined8 *)((long)pvVar5 + uVar16);
                            *puVar28 = *puVar32;
                            _memmove(puVar28 + -((long)uVar16 >> 3),pvVar30,uVar16);
                            *puVar26 = puVar28 + -((long)uVar16 >> 3);
                            puVar26[1] = puVar28 + 1;
                            puVar26[2] = (void *)((long)pvVar5 + uVar19 * 8);
                            if (pvVar30 != (void *)0x0) {
                              operator_delete(pvVar30,uVar16);
                            }
                          }
                          else {
                            *puVar28 = *puVar32;
                            puVar26[1] = puVar28 + 1;
                          }
                        }
                        puVar11 = puVar11 + 1;
                      } while (puVar11 != puVar17);
                      lVar25 = puVar12[3];
                    }
                    uVar8 = uVar8 + 1;
                  } while (uVar8 < *(ulong *)(lVar25 + 0x28));
                }
              }
              else {
                if (*(long *)(lVar25 + 0x28) == 0) {
                  uVar8 = 0;
                  uVar14 = 0;
                }
                else {
                  FUN_00045e10(&local_d0);
                  lVar25 = puVar12[3];
                  uVar14 = *(ulong *)(lVar25 + 0x28);
                  uVar8 = (long)local_a0 - (long)local_a8 >> 3;
                  if (uVar14 < uVar8 || uVar14 - uVar8 == 0) {
                    if (uVar14 < uVar8) {
                      local_a0 = (void *)((long)local_a8 + uVar14 * 8);
                    }
                  }
                  else {
                    FUN_00045e10(&local_a8,uVar14 - uVar8);
                    lVar25 = puVar12[3];
                    uVar14 = *(ulong *)(lVar25 + 0x28);
                  }
                  uVar8 = 0;
                  if (uVar14 != 0) {
                    uVar19 = uVar8;
                    uVar16 = 0;
                    do {
                      uVar23 = uVar14;
                      if (uVar14 <= uVar16 + 1) {
                        uVar23 = uVar16 + 1;
                      }
                      uVar21 = uVar23 - 1;
                      if (uVar16 != uVar21) {
                        uVar8 = *(long *)(lVar25 + 0x20) + uVar16;
                        uVar22 = uVar8 >> 8;
                        uVar24 = uVar8 & 0xff;
                        lVar15 = -uVar16;
                        do {
                          uVar8 = uVar8 + 1;
                          if (*(long *)(*(long *)(*(long *)(lVar25 + 8) + (uVar8 >> 8) * 8) +
                                       (uVar8 & 0xff) * 0x10) !=
                              *(long *)(*(long *)(*(long *)(lVar25 + 8) + uVar22 * 8) +
                                       uVar24 * 0x10)) {
                            uVar21 = -lVar15;
                            uVar23 = 1 - lVar15;
                            break;
                          }
                          lVar15 = lVar15 + -1;
                        } while (1 - uVar23 != lVar15);
                      }
                      uVar8 = uVar19;
                      if (uVar16 <= uVar21) {
                        do {
                          local_d0[uVar16] = uVar19;
                          if (((uVar8 == uVar19) &&
                              (lVar15 = *(long *)puVar12[4], uVar8 = uVar19,
                              uVar19 < (ulong)(((long *)puVar12[4])[1] - lVar15 >> 3))) &&
                             (uVar14 = uVar16 + *(long *)(lVar25 + 0x20),
                             *(long *)(*(long *)(*(long *)(lVar25 + 8) + (uVar14 >> 8) * 8) +
                                       (uVar14 & 0xff) * 0x10 + 8) == *(long *)(lVar15 + uVar19 * 8)
                             )) {
                            uVar8 = uVar19 + 1;
                          }
                          uVar16 = uVar16 + 1;
                        } while (uVar21 + 1 != uVar16);
                        uVar14 = *(ulong *)(lVar25 + 0x28);
                      }
                      uVar19 = uVar8;
                      uVar16 = uVar23;
                    } while (uVar23 < uVar14);
                  }
                }
                lVar15 = *(long *)puVar12[4];
                if (uVar8 == ((long *)puVar12[4])[1] - lVar15 >> 3) {
                  if (uVar14 == 0) goto LAB_00047028;
                  do {
                    uVar16 = uVar8;
                    if (uVar14 - 1 == 0) {
LAB_00046fac:
                      uVar19 = 0;
                      bVar27 = true;
                      if (uVar14 != 0) {
LAB_00046fcc:
                        uVar23 = uVar19;
                        do {
                          *(ulong *)((long)local_a8 + uVar23 * 8) = uVar8;
                          if ((uVar8 != 0) && (uVar16 == uVar8)) {
                            uVar16 = uVar23 + *(long *)(lVar25 + 0x20);
                            uVar16 = uVar8 - (*(long *)(*(long *)(*(long *)(lVar25 + 8) +
                                                                 (uVar16 >> 8) * 8) +
                                                        (uVar16 & 0xff) * 0x10 + 8) ==
                                             *(long *)(lVar15 + uVar8 * 8 + -8));
                          }
                          uVar23 = uVar23 + 1;
                        } while (uVar14 != uVar23);
                      }
                    }
                    else {
                      uVar19 = *(long *)(lVar25 + 0x20) + (uVar14 - 1);
                      lVar18 = -uVar14;
                      uVar23 = (uVar14 + *(long *)(lVar25 + 0x20)) - 2;
                      while (lVar18 = lVar18 + 1,
                            *(long *)(*(long *)(*(long *)(lVar25 + 8) + (uVar23 >> 8) * 8) +
                                     (uVar23 & 0xff) * 0x10) ==
                            *(long *)(*(long *)(*(long *)(lVar25 + 8) + (uVar19 >> 8) * 8) +
                                     (uVar19 & 0xff) * 0x10)) {
                        uVar23 = uVar23 - 1;
                        if (lVar18 == -1) goto LAB_00046fac;
                      }
                      bVar27 = false;
                      uVar19 = -lVar18;
                      if (uVar19 < uVar14) goto LAB_00046fcc;
                    }
                    uVar8 = uVar16;
                    uVar14 = uVar19;
                  } while (!bVar27);
                  goto LAB_00047028;
                }
              }
              if (local_a8 != (void *)0x0) {
                local_a0 = local_a8;
                operator_delete(local_a8,local_98 - (long)local_a8);
              }
              if (local_d0 != (undefined8 *)0x0) {
                local_c8 = local_d0;
                operator_delete(local_d0,(long)local_c0 - (long)local_d0);
              }
            }
          }
LAB_000471f0:
          if (*(ulong *)param_1[7] <= (ulong)(((long *)param_1[6])[1] - *(long *)param_1[6] >> 3)) {
            uVar6 = 0;
            goto LAB_000472b0;
          }
        }
LAB_0004720c:
        uVar6 = 1;
        if ((param_5 <= uVar9) || (uVar8 = uVar9 + 4, uVar14 = uVar9, param_4 < uVar9 + 4))
        goto LAB_000472b0;
      } while( true );
    }
    goto LAB_000472ac;
  }
  lVar15 = *param_1;
  puVar12 = *(undefined8 **)(lVar15 + 8);
  *(undefined8 *)(lVar15 + 0x28) = 0;
  lVar25 = *(long *)(lVar15 + 0x10) - (long)puVar12;
  while (uVar8 = lVar25 >> 3, 2 < uVar8) {
    operator_delete((void *)*puVar12,0x1000);
    puVar12 = (undefined8 *)(*(long *)(lVar15 + 8) + 8);
    *(undefined8 **)(lVar15 + 8) = puVar12;
    lVar25 = *(long *)(lVar15 + 0x10) - (long)puVar12;
  }
  if (uVar8 == 1) {
    uVar6 = 0x80;
LAB_00047290:
    *(undefined8 *)(lVar15 + 0x20) = uVar6;
  }
  else if (uVar8 == 2) {
    uVar6 = 0x100;
    goto LAB_00047290;
  }
  pvVar30 = *(void **)param_1[1];
  sVar7 = ((undefined8 *)param_1[1])[1] - (long)pvVar30;
  if (0 < (long)sVar7) {
    _bzero(pvVar30,sVar7);
  }
LAB_000472ac:
  uVar6 = 1;
LAB_000472b0:
  if (*(long *)PTR____stack_chk_guard_00168028 != local_90) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail(uVar6);
  }
  return;
code_r0x00046444:
  operator_delete((void *)*puVar12,0x1000);
  *(long *)(lVar25 + 8) = *(long *)(lVar25 + 8) + 8;
  *(long *)(lVar25 + 0x20) = *(long *)(lVar25 + 0x20) + -0x100;
  goto LAB_000463d0;
}

