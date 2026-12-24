
void FUN_0004f79c(float param_1,int param_2)

{
  double *pdVar1;
  double *pdVar2;
  char cVar3;
  char cVar4;
  long lVar5;
  char *pcVar6;
  long *plVar7;
  bool bVar8;
  bool bVar9;
  bool bVar10;
  bool bVar11;
  undefined8 uVar12;
  long lVar13;
  ulong uVar14;
  ulong uVar15;
  void *pvVar16;
  undefined8 *puVar17;
  undefined8 *puVar18;
  char *pcVar19;
  char *pcVar20;
  undefined8 *puVar21;
  long lVar22;
  long lVar23;
  long *plVar24;
  float fVar25;
  double local_d0;
  long *local_c8;
  long *local_c0;
  long local_b8;
  int local_ac;
  char *local_a8;
  char *local_a0;
  long local_98;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_00168028;
  local_ac = param_2;
  if (((uint)(param_2 - 6U < 0x15) & 0x1c0001U >> (ulong)(param_2 - 6U & 0x1f)) != 0) {
LAB_0004f7f0:
    uVar12 = 0;
    goto LAB_0004fa28;
  }
  uVar12 = FUN_0003eefc(2);
  if (((int)uVar12 == 0) || (uVar12 = FUN_00070314(), (int)uVar12 == 0)) goto LAB_0004fa28;
  lVar13 = FUN_0007011c();
  uVar12 = 0;
  if (lVar13 == 0) goto LAB_0004fa28;
  lVar13 = FUN_00070754();
  uVar12 = 0;
  if (lVar13 == 0) goto LAB_0004fa28;
  FUN_000716a0();
  uVar12 = FUN_00073ff4();
  if ((int)uVar12 == 0) goto LAB_0004fa28;
  FUN_000716a0();
  uVar14 = FUN_0007c660();
  if ((uVar14 >> 0x20 == 0) || (uVar15 = FUN_0007011c(), uVar14 == uVar15)) goto LAB_0004f7f0;
  uVar12 = 0;
  if ((param_2 == 8) || (param_2 == 0xd)) goto LAB_0004fa28;
  bVar8 = false;
  bVar10 = false;
  bVar11 = false;
  if (((uint)param_1 >> 0x17 & 0xff) < 0xff) {
    bVar8 = false;
    bVar10 = false;
    bVar11 = true;
    if (!NAN(param_1)) {
      bVar8 = param_1 < 1.4;
      bVar10 = param_1 == 1.4;
      bVar11 = false;
    }
  }
  bVar9 = true;
  if ((bVar10 || bVar8 != bVar11) && (bVar9 = false, !NAN(param_1))) {
    bVar9 = param_1 < 1.4;
  }
  fVar25 = 1.4;
  if (!bVar9) {
    fVar25 = param_1;
  }
  if (param_2 == 0xb) {
    param_1 = fVar25;
  }
  lVar13 = (long)param_2;
  lVar5 = lVar13 * 0x108;
  puVar21 = &DAT_0016fa18 + lVar13 * 0x21;
  std::mutex::lock();
  local_c8 = (long *)0x0;
  local_c0 = (long *)0x0;
  local_b8 = 0;
  std::mutex::lock();
  if (DAT_00171640 == (undefined8 *)0x0) {
LAB_0004f99c:
    std::mutex::unlock();
    uVar12 = 0;
  }
  else {
    puVar17 = &DAT_00171640;
    puVar18 = DAT_00171640;
    do {
      lVar23 = 8;
      if (param_2 <= *(int *)(puVar18 + 4)) {
        lVar23 = 0;
        puVar17 = puVar18;
      }
      puVar18 = *(undefined8 **)((long)puVar18 + lVar23);
    } while (puVar18 != (undefined8 *)0x0);
    if ((((undefined8 **)puVar17 == &DAT_00171640) || (param_2 < *(int *)(puVar17 + 4))) ||
       ((long *)puVar17[5] == (long *)puVar17[6])) goto LAB_0004f99c;
    if (&local_c8 != (long **)(puVar17 + 5)) {
      FUN_0004fee0(&local_c8);
    }
    std::mutex::unlock();
    if ((&DAT_0016fa70)[lVar5] == '\0') {
      *(undefined1 *)((long)&DAT_0016fa78 + lVar5 + 1) = 1;
      FUN_00041aa4(puVar21);
      plVar7 = local_c0;
      if (local_c8 != local_c0) {
        lVar23 = 0;
        plVar24 = local_c8;
        do {
          if (*plVar24 != 0) {
            if ((plVar24[1] != plVar24[2]) && (plVar24[4] != plVar24[5])) {
              lVar22 = plVar24[2] - plVar24[1];
              FUN_0004c3d0(&local_a8,lVar22);
              uVar14 = FUN_0003ebf4(*plVar24,local_a8,lVar22);
              if ((uVar14 & 1) != 0) {
                pcVar19 = (char *)plVar24[1];
                if ((long)local_a0 - (long)local_a8 == plVar24[2] - (long)pcVar19) {
                  pcVar6 = local_a8;
                  if (local_a8 == local_a0) {
                    bVar8 = true;
                  }
                  else {
                    do {
                      pcVar20 = pcVar6 + 1;
                      bVar8 = *pcVar6 == *pcVar19;
                      pcVar19 = pcVar19 + 1;
                      pcVar6 = pcVar20;
                    } while (bVar8 && pcVar20 != local_a0);
                  }
                }
                else {
                  bVar8 = false;
                }
                pdVar2 = (double *)plVar24[4];
                pdVar1 = pdVar2;
                pcVar19 = local_a8;
                if ((long)local_a0 - (long)local_a8 == plVar24[5] - (long)pdVar2) {
                  do {
                    if (pcVar19 == local_a0) goto LAB_0004fb78;
                    cVar3 = *pcVar19;
                    cVar4 = *(char *)pdVar1;
                    pdVar1 = (double *)((long)pdVar1 + 1);
                    pcVar19 = pcVar19 + 1;
                  } while (cVar3 == cVar4);
                }
                if (bVar8) {
LAB_0004fb78:
                  pdVar1 = &local_d0;
                  if (param_2 != 0xb || lVar22 != 8) {
                    pdVar1 = pdVar2;
                  }
                  local_d0 = (double)param_1;
                  uVar14 = FUN_00041c20(puVar21,*plVar24,pdVar1,lVar22);
                  lVar23 = lVar23 + (uVar14 & 0xffffffff);
                }
              }
              if (local_a8 != (char *)0x0) {
                local_a0 = local_a8;
                operator_delete(local_a8,local_98 - (long)local_a8);
              }
            }
          }
          plVar24 = plVar24 + 7;
        } while (plVar24 != plVar7);
        if (lVar23 != 0) {
          (&DAT_0016fa80)[lVar13 * 0x21] =
               ((long)local_c0 - (long)local_c8 >> 3) * 0x6db6db6db6db6db7;
          (&DAT_0016fa88)[lVar13 * 0x21] = lVar23;
          *(undefined1 *)((long)&DAT_0016fa78 + lVar5 + 2) = (&DAT_0016fa70)[lVar5];
          *(undefined1 *)((long)&DAT_0016fa78 + lVar5 + 1) = 0;
          if (param_2 == 0xb) {
            _snprintf((char *)&local_a8,0x40,"ACTIVE (%.1fx)");
            std::string::assign(&DAT_001705e8);
          }
          else {
            std::string::assign(&DAT_0016fa90 + lVar5);
          }
          goto LAB_0004fc8c;
        }
      }
      std::mutex::lock();
      FUN_0004fd0c(&DAT_00171638,&local_ac);
      FUN_0004fdd4();
      std::mutex::unlock();
      FUN_00041aa4(puVar21);
      uVar12 = 0;
      *(undefined1 *)((long)&DAT_0016fa78 + lVar5 + 1) = 0;
    }
    else if (param_2 == 0xb) {
      local_d0 = (double)param_1;
      FUN_00042ac4(&DAT_00170570,&local_d0,8);
      _snprintf((char *)&local_a8,0x40,"ACTIVE (%.1fx)");
      std::string::assign(&DAT_001705e8);
LAB_0004fc8c:
      uVar12 = 1;
    }
    else {
      *(undefined1 *)((long)&DAT_0016fa78 + lVar5 + 2) = 1;
      std::string::assign(&DAT_0016fa90 + lVar5);
      uVar12 = 1;
    }
  }
  plVar24 = local_c8;
  plVar7 = local_c0;
  if (local_c8 != (long *)0x0) {
    for (; plVar24 != plVar7; plVar7 = plVar7 + -7) {
      pvVar16 = (void *)plVar7[-3];
      if (pvVar16 != (void *)0x0) {
        plVar7[-2] = (long)pvVar16;
        operator_delete(pvVar16,plVar7[-1] - (long)pvVar16);
      }
      pvVar16 = (void *)plVar7[-6];
      if (pvVar16 != (void *)0x0) {
        plVar7[-5] = (long)pvVar16;
        operator_delete(pvVar16,plVar7[-4] - (long)pvVar16);
      }
    }
    local_c0 = plVar24;
    operator_delete(local_c8,local_b8 - (long)local_c8);
  }
  std::mutex::unlock();
LAB_0004fa28:
  if (*(long *)PTR____stack_chk_guard_00168028 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(uVar12);
}

