
/* WARNING: Function: _objc_claimAutoreleasedReturnValue replaced with injection: _objc_retain_fixup
    */
/* WARNING: Function: _objc_retain replaced with injection: _objc_retain_fixup */
/* WARNING: Function: _objc_release replaced with injection: _objc_release_fixup */
/* WARNING: Function: _objc_storeStrong replaced with injection: _objc_store_fixup */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00058464(void)

{
  undefined *puVar1;
  undefined *puVar2;
  ulong uVar3;
  size_t sVar4;
  char ******ppppppcVar5;
  undefined1 auVar6 [8];
  undefined1 *puVar7;
  char ******ppppppcVar8;
  undefined8 uVar9;
  char *****pppppcVar10;
  undefined8 uVar11;
  undefined *puVar12;
  float fVar13;
  float fVar14;
  byte bVar15;
  float fVar16;
  float fVar17;
  bool bVar18;
  bool bVar19;
  bool bVar20;
  bool bVar21;
  bool bVar22;
  bool bVar23;
  int iVar24;
  long lVar25;
  long lVar26;
  ulong uVar27;
  ulong uVar28;
  ostream *poVar29;
  undefined8 ******ppppppuVar30;
  undefined8 uVar31;
  ID IVar32;
  ID IVar33;
  ID IVar34;
  ID IVar35;
  undefined8 *puVar36;
  char *pcVar37;
  undefined1 *puVar38;
  char ******ppppppcVar39;
  FILE *pFVar40;
  FILE *pFVar41;
  undefined1 *puVar42;
  uint uVar43;
  undefined8 uVar44;
  char ****ppppcVar45;
  undefined8 *puVar46;
  char *pcVar47;
  undefined1 *puVar48;
  char cVar49;
  undefined8 *puVar50;
  void *pvVar51;
  float fVar52;
  double extraout_d0;
  double extraout_d0_00;
  double dVar53;
  double extraout_d0_01;
  double extraout_d0_02;
  double extraout_d0_03;
  double extraout_d0_04;
  undefined8 uVar54;
  double dVar55;
  undefined *local_488;
  undefined8 uStack_480;
  code *local_478;
  undefined *puStack_470;
  void *local_468 [2];
  undefined7 local_458;
  char cStack_451;
  undefined8 *****local_450;
  size_t local_448;
  undefined7 local_440;
  byte bStack_439;
  char *****local_438;
  undefined1 *local_430;
  undefined8 local_428;
  char *****local_420;
  undefined1 *puStack_418;
  ulong local_410;
  undefined1 local_400 [8];
  __darwin_ino64_t _Stack_3f8;
  ulong uStack_3f0;
  undefined8 uStack_3e8;
  __darwin_time_t _Stack_3e0;
  long lStack_3d8;
  long local_3d0;
  long lStack_3c8;
  __darwin_time_t _Stack_3c0;
  long lStack_3b8;
  __darwin_time_t local_3b0;
  long lStack_3a8;
  undefined1 *local_3a0;
  blkcnt_t bStack_398;
  undefined8 local_390;
  undefined8 uStack_388;
  __int64_t _Stack_380;
  __int64_t _Stack_378;
  ios aiStack_260 [160];
  undefined1 local_1c0 [8];
  undefined1 *puStack_1b8;
  undefined8 local_1b0;
  undefined8 uStack_1a8;
  __darwin_time_t _Stack_1a0;
  long lStack_198;
  long local_190;
  long lStack_188;
  __darwin_time_t _Stack_180;
  void *local_178;
  __darwin_time_t local_170;
  ulong uStack_168;
  undefined1 *local_160;
  blkcnt_t local_158;
  undefined *local_150;
  undefined8 uStack_148;
  __int64_t _Stack_140;
  __int64_t _Stack_138;
  char acStack_130 [120];
  long local_b8;
  
  local_b8 = *(long *)PTR____stack_chk_guard_00168028;
  if (DAT_001718d1 != 0) {
    pcVar47 = *(char **)PTR_VTT_00168310;
    uVar44 = *(undefined8 *)(PTR_VTT_00168310 + 0x18);
    puVar1 = PTR_vtable_001684c0 + 0x40;
    ppppppcVar8 = *(char *******)PTR_VTT_00168440;
    pppppcVar10 = *(char ******)(PTR_VTT_00168440 + 8);
    puVar2 = PTR_vtable_00168480 + 0x10;
    uVar9 = *(undefined8 *)(PTR_VTT_00168440 + 0x10);
    uVar11 = *(undefined8 *)(PTR_VTT_00168440 + 0x18);
    do {
      if (DAT_001718d0 != '\0') {
        sVar4 = DAT_00171718;
        if ((DAT_00171720._7_1_ & 0x80) == 0) {
          sVar4 = (ulong)DAT_00171720._7_1_;
        }
        if ((sVar4 != 0) && (DAT_0016c5b8 != '\0')) {
          lVar25 = std::chrono::steady_clock::now();
          puVar12 = PTR___dispatch_main_q_001681b0;
          if (DAT_001718d8 <= lVar25) {
            do {
              bVar15 = DAT_001718e8;
              cVar49 = '\x01';
              bVar21 = (bool)ExclusiveMonitorPass(0x1718e8,0x10);
              if (bVar21) {
                DAT_001718e8 = 1;
                cVar49 = ExclusiveMonitorsStatus();
              }
            } while (cVar49 != '\0');
            if ((bVar15 & 1) == 0) {
              DAT_001718d8 = lVar25 + 2000000000;
              iVar24 = FUN_0003eefc(2);
              if ((((iVar24 != 0) && (iVar24 = FUN_00070314(), iVar24 != 0)) &&
                  (lVar26 = FUN_0007011c(), lVar26 != 0)) && (lVar26 = FUN_00070754(), lVar26 != 0))
              {
                FUN_000716a0();
                iVar24 = FUN_00073ff4();
                if (iVar24 != 0) {
                  FUN_000716a0();
                  uVar27 = FUN_0007c660();
                  if ((uVar27 >> 0x20 != 0) && (uVar28 = FUN_0007011c(), uVar27 != uVar28)) {
                    std::string::string((string *)local_400,(string *)&DAT_00171710);
                    local_488 = PTR___NSConcreteStackBlock_00168190;
                    uStack_480 = 0xc6000000;
                    local_478 = FUN_0005ec88;
                    puStack_470 = &DAT_00169308;
                    std::string::string((string *)local_468,(string *)local_400);
                    _dispatch_async(puVar12,&local_488);
                    if (cStack_451 < '\0') {
                      operator_delete(local_468[0],
                                      CONCAT17(cStack_451,local_458) & 0x7fffffffffffffff);
                    }
                    if ((long)uStack_3f0 < 0) {
                      operator_delete((void *)local_400,uStack_3f0 & 0x7fffffffffffffff);
                    }
                    goto LAB_00058794;
                  }
                }
              }
              local_400 = (undefined1  [8])operator_new(0x30);
              uStack_3f0 = 0x8000000000000030;
              _Stack_3f8 = 0x2a;
              builtin_strncpy((char *)local_400,"External support blocked: license required",0x2b);
              std::mutex::lock();
              std::string::operator=((string *)&DAT_00171728,(string *)local_400);
              std::mutex::unlock();
              if ((long)uStack_3f0 < 0) {
                operator_delete((void *)local_400,uStack_3f0 & 0x7fffffffffffffff);
              }
              DAT_001718e8 = 0;
            }
          }
LAB_00058794:
          fVar17 = DAT_00171954;
          fVar16 = DAT_00171950;
          fVar14 = DAT_0016c67c;
          fVar13 = DAT_0016c678;
          if ((0.0 < DAT_00171954) && (0.0 < DAT_00171950 && DAT_001718e0 <= lVar25)) {
            DAT_001718e0 = lVar25 + 100000000;
            std::mutex::lock();
            bVar15 = DAT_00171720._7_1_;
            if (DAT_00171931 == '\0') {
              sVar4 = DAT_00171718;
              if (-1 < (char)DAT_00171720._7_1_) {
                sVar4 = (ulong)DAT_00171720._7_1_;
              }
              puVar38 = (undefined1 *)(sVar4 + 0xc);
              if ((undefined1 *)0x7fffffffffffffef < puVar38) {
                    /* WARNING: Subroutine does not return */
                FUN_0004dc80(&local_420);
              }
              if (puVar38 < (undefined1 *)((long)&MACH_HEADER.sizeofcmds + 3)) {
                puStack_418 = (undefined1 *)0x0;
                local_420 = (char *****)0x0;
                ppppppcVar39 = &local_420;
                local_410 = (long)puVar38 << 0x38;
                if (sVar4 != 0) goto LAB_0005889c;
              }
              else {
                uVar27 = ((ulong)puVar38 | 0xf) + 1;
                ppppppcVar39 = operator_new(uVar27);
                local_410 = uVar27 | 0x8000000000000000;
                local_420 = (char *****)ppppppcVar39;
                puStack_418 = puVar38;
LAB_0005889c:
                puVar36 = DAT_00171710;
                if (-1 < (char)bVar15) {
                  puVar36 = &DAT_00171710;
                }
                _memmove(ppppppcVar39,puVar36,sVar4);
              }
              builtin_strncpy((char *)((long)ppppppcVar39 + sVar4),"/aim_cfg.txt",0xd);
              uVar27 = local_410;
              puVar38 = puStack_418;
              if (-1 < (long)local_410) {
                puVar38 = (undefined1 *)(local_410 >> 0x38);
              }
              puVar42 = puVar38 + 4;
              if ((undefined1 *)0x7fffffffffffffef < puVar42) {
                    /* WARNING: Subroutine does not return */
                FUN_0004dc80(&local_438);
              }
              if (puVar42 < (undefined1 *)((long)&MACH_HEADER.sizeofcmds + 3)) {
                local_430 = (undefined1 *)0x0;
                local_438 = (char *****)0x0;
                ppppppcVar39 = &local_438;
                local_428 = (long)puVar42 << 0x38;
                if (puVar38 != (undefined1 *)0x0) goto LAB_00058948;
              }
              else {
                uVar28 = ((ulong)puVar42 | 0xf) + 1;
                ppppppcVar39 = operator_new(uVar28);
                local_428 = uVar28 | 0x8000000000000000;
                local_438 = (char *****)ppppppcVar39;
                local_430 = puVar42;
LAB_00058948:
                ppppppcVar5 = (char ******)local_420;
                if (-1 < (long)uVar27) {
                  ppppppcVar5 = &local_420;
                }
                _memmove(ppppppcVar39,ppppppcVar5,(size_t)puVar38);
              }
              builtin_strncpy((char *)((long)ppppppcVar39 + (long)puVar38),".new",5);
              local_1c0 = (undefined1  [8])pppppcVar10;
              local_150 = puVar1;
              *(undefined8 *)(local_1c0 + (long)pppppcVar10[-3]) = uVar9;
              ppppcVar45 = *(char *****)((long)local_1c0 + -0x18);
              std::ios_base::init(local_1c0 + (long)ppppcVar45);
              pcVar37 = acStack_130 + (long)(ppppcVar45 + -1);
              pcVar37[0] = '\0';
              pcVar37[1] = '\0';
              pcVar37[2] = '\0';
              pcVar37[3] = '\0';
              pcVar37[4] = '\0';
              pcVar37[5] = '\0';
              pcVar37[6] = '\0';
              pcVar37[7] = '\0';
              pcVar37 = acStack_130 + (long)ppppcVar45;
              pcVar37[0] = -1;
              pcVar37[1] = -1;
              pcVar37[2] = -1;
              pcVar37[3] = -1;
              local_1c0 = (undefined1  [8])(PTR_vtable_001684c0 + 0x18);
              local_150 = PTR_vtable_001684c0 + 0x40;
              std::streambuf::streambuf((streambuf *)&puStack_1b8);
              local_170 = 0;
              local_178 = (void *)0x0;
              local_160 = (undefined1 *)0x0;
              uStack_168 = 0;
              local_158 = CONCAT44(local_158._4_4_,0x10);
              DAT_0016c210 = 0x300000000;
              DAT_0016c221 = 0;
              DAT_0016c224 = '\0';
              DAT_0016c200 = 0;
              DAT_0016c22c = DAT_0016c21c;
              DAT_0016c234 = 1;
              DAT_0016c236 = 0;
              puStack_1b8 = puVar2;
              iVar24 = FUN_0003eefc(1);
              if ((((iVar24 == 0) || (iVar24 = FUN_00070314(), iVar24 == 0)) ||
                  (lVar26 = FUN_0007011c(), lVar26 == 0)) || (lVar26 = FUN_00070754(), lVar26 == 0))
              {
LAB_00058a58:
                bVar21 = false;
              }
              else {
                FUN_000716a0();
                iVar24 = FUN_00073ff4();
                if (iVar24 == 0) goto LAB_00058a58;
                FUN_000716a0();
                uVar27 = FUN_0007c660();
                if (uVar27 >> 0x20 == 0) goto LAB_00058a58;
                uVar28 = FUN_0007011c();
                bVar21 = uVar27 != uVar28;
              }
              iVar24 = FUN_0003eefc(0);
              if (((iVar24 == 0) || (iVar24 = FUN_00070314(), iVar24 == 0)) ||
                 ((lVar26 = FUN_0007011c(), lVar26 == 0 || (lVar26 = FUN_00070754(), lVar26 == 0))))
              {
LAB_00058aa0:
                bVar22 = false;
              }
              else {
                FUN_000716a0();
                iVar24 = FUN_00073ff4();
                if (iVar24 == 0) goto LAB_00058aa0;
                FUN_000716a0();
                uVar27 = FUN_0007c660();
                if (uVar27 >> 0x20 == 0) goto LAB_00058aa0;
                uVar28 = FUN_0007011c();
                bVar22 = uVar27 != uVar28;
              }
              iVar24 = FUN_0003eefc(2);
              if (((iVar24 == 0) || (iVar24 = FUN_00070314(), iVar24 == 0)) ||
                 ((lVar26 = FUN_0007011c(), lVar26 == 0 || (lVar26 = FUN_00070754(), lVar26 == 0))))
              {
LAB_00058ae8:
                bVar23 = false;
              }
              else {
                FUN_000716a0();
                iVar24 = FUN_00073ff4();
                if (iVar24 == 0) goto LAB_00058ae8;
                FUN_000716a0();
                uVar27 = FUN_0007c660();
                if (uVar27 >> 0x20 == 0) goto LAB_00058ae8;
                uVar28 = FUN_0007011c();
                bVar23 = uVar27 != uVar28;
              }
              lVar26 = std::chrono::steady_clock::now();
              dVar55 = (double)lVar26 / 1000000000.0 - DAT_00171948;
              cVar49 = false;
              if ((bVar23) && (dVar55 < 0.5)) {
                cVar49 = DAT_001718e9;
              }
              uVar31 = std::ostream::operator<<((ostream *)local_1c0,(bool)(bVar21 & DAT_0016c208));
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,DAT_0016c228);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,DAT_0016c218);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              fVar52 = 1.0;
              if (DAT_0016c224 == '\0') {
                fVar52 = DAT_0016c258;
              }
              uVar31 = std::ostream::operator<<(poVar29,fVar52);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              fVar52 = 2.0;
              if (DAT_0016c224 == '\0') {
                fVar52 = DAT_0016c230;
              }
              uVar31 = std::ostream::operator<<(poVar29,fVar52);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,(bool)DAT_0016c222);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,(bool)DAT_0016c223);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,DAT_0016c210._4_4_);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,fVar16);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,fVar17);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,DAT_0016c21c);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,DAT_0016c21c);
              poVar29 = (ostream *)FUN_00052390(uVar31," 0 ",3);
              uVar31 = std::ostream::operator<<(poVar29,(bool)(bVar21 & DAT_0016c220));
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,0);
              poVar29 = (ostream *)FUN_00052390(uVar31," 1 ",3);
              uVar31 = std::ostream::operator<<(poVar29,fVar16 * fVar13);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,fVar17 * fVar14);
              poVar29 = (ostream *)FUN_00052390(uVar31," 0 0 ",5);
              uVar31 = std::ostream::operator<<(poVar29,fVar16 * fVar13);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,fVar17 * fVar14);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,DAT_0016c204);
              poVar29 = (ostream *)FUN_00052390(uVar31," 1 ",3);
              uVar31 = std::ostream::operator<<(poVar29,0);
              poVar29 = (ostream *)FUN_00052390(uVar31," 0 ",3);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,DAT_0016c374);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              bVar21 = false;
              bVar19 = false;
              bVar20 = false;
              if (((uint)DAT_0016c378 >> 0x17 & 0xff) < 0xff) {
                bVar21 = false;
                bVar19 = false;
                bVar20 = true;
                if (!NAN(DAT_0016c378)) {
                  bVar21 = DAT_0016c378 < 1.4;
                  bVar19 = DAT_0016c378 == 1.4;
                  bVar20 = false;
                }
              }
              bVar18 = true;
              if ((bVar19 || bVar21 != bVar20) && (bVar18 = false, !NAN(DAT_0016c378))) {
                bVar18 = DAT_0016c378 < 1.4;
              }
              fVar52 = 1.4;
              if (!bVar18) {
                fVar52 = DAT_0016c378;
              }
              uVar31 = std::ostream::operator<<(poVar29,fVar52);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,60.0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              *(undefined8 *)(poVar29 + *(long *)(*(long *)poVar29 + -0x18) + 0x10) = 0x11;
              lVar26 = std::chrono::system_clock::now();
              uVar31 = std::ostream::operator<<(poVar29,(double)lVar26 / 1000000.0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,(bool)(dVar55 < 0.5 & DAT_0016c348));
              local_400[0] = (duration)0x20;
              uVar31 = FUN_00052390(uVar31,local_400,1);
              poVar29 = (ostream *)FUN_00052390(uVar31,"0 0 ",4);
              uVar31 = std::ostream::operator<<(poVar29,(bool)cVar49);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(uVar31,local_400,1);
              uVar31 = std::ostream::operator<<(poVar29,5.0);
              local_400[0] = (duration)0x20;
              uVar31 = FUN_00052390(uVar31,local_400,1);
              poVar29 = (ostream *)FUN_00052390(uVar31,"0 0 ",4);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              uVar31 = FUN_00052390(uVar31,local_400,1);
              poVar29 = (ostream *)FUN_00052390(uVar31,"0 1 0 0 ",8);
              uVar31 = std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              uVar31 = FUN_00052390(uVar31,local_400,1);
              uVar31 = FUN_00052390(uVar31,"0 0 ",4);
              FUN_00052390(uVar31,"0 ",2);
              std::ostream::operator<<((ostream *)local_1c0,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(local_1c0,local_400,1);
              std::ostream::operator<<(poVar29,60.0);
              FUN_00052390(local_1c0," 0",2);
              FUN_00052390(local_1c0," 0",2);
              FUN_00052390(local_1c0," 0",2);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(local_1c0,local_400,1);
              std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(local_1c0,local_400,1);
              std::ostream::operator<<(poVar29,0);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(local_1c0,local_400,1);
              bVar21 = false;
              if (dVar55 < 0.5) {
                bVar21 = (bool)(bVar23 & bVar22 & DAT_0016c367);
              }
              uVar31 = std::ostream::operator<<(poVar29,bVar21);
              FUN_00052390(uVar31," 0 0",4);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(local_1c0,local_400,1);
              std::ostream::operator<<(poVar29,0);
              FUN_00052390(local_1c0," 0",2);
              FUN_00052390(local_1c0," 0 0 0",6);
              FUN_00052390(local_1c0," 0 0 0 0 0",10);
              FUN_00052390(local_1c0," 0 0",4);
              FUN_00052390(local_1c0," 0",2);
              FUN_00052390(local_1c0," 0",2);
              FUN_00052390(local_1c0," 0 0 0 0 0 0 0 0 0 0 0 0 0 0",0x1c);
              local_400[0] = (duration)0x20;
              poVar29 = (ostream *)FUN_00052390(local_1c0,local_400,1);
              std::ostream::operator<<(poVar29,1);
              local_400[0] = (duration)0xa;
              FUN_00052390(local_1c0,local_400,1);
              std::stringbuf::str();
              ppppppuVar30 = (undefined8 ******)local_450;
              uVar28 = (ulong)bStack_439;
              uVar27 = local_448;
              if ((bStack_439 & 0x80) == 0) {
                uVar27 = uVar28;
              }
              uVar3 = DAT_001717d8;
              if (-1 < (char)DAT_001717e0._7_1_) {
                uVar3 = (ulong)DAT_001717e0._7_1_;
              }
              if (uVar27 == uVar3) {
                pcVar37 = DAT_001717d0;
                if (-1 < (char)DAT_001717e0._7_1_) {
                  pcVar37 = (char *)&DAT_001717d0;
                }
                if ((char)bStack_439 < '\0') {
                  if ((local_448 != 0) &&
                     (iVar24 = _memcmp(local_450,pcVar37,local_448), iVar24 != 0))
                  goto LAB_00059294;
                  goto LAB_00059398;
                }
                if (bStack_439 != 0) {
                  ppppppuVar30 = &local_450;
                  do {
                    if (*(char *)ppppppuVar30 != *pcVar37) goto LAB_00059294;
                    uVar28 = uVar28 - 1;
                    pcVar37 = pcVar37 + 1;
                    ppppppuVar30 = (undefined8 ******)((long)ppppppuVar30 + 1);
                  } while (uVar28 != 0);
                }
              }
              else {
LAB_00059294:
                FUN_00048d98(local_400,&local_438,0x10);
                ppppppuVar30 = (undefined8 ******)local_450;
                if (-1 < (long)(char)bStack_439) {
                  ppppppuVar30 = &local_450;
                }
                sVar4 = local_448;
                if (-1 < (char)bStack_439) {
                  sVar4 = (long)(char)bStack_439;
                }
                FUN_00052390(local_400,ppppppuVar30,sVar4);
                lVar26 = std::filebuf::close();
                if (lVar26 == 0) {
                  std::ios_base::clear
                            ((int)local_400 + (int)*(undefined8 *)((long)local_400 + -0x18));
                }
                if ((*(byte *)((long)&_Stack_3e0 + *(long *)((long)local_400 + -0x18)) & 5) == 0) {
                  ppppppcVar39 = (char ******)local_438;
                  if (-1 < (long)local_428) {
                    ppppppcVar39 = &local_438;
                  }
                  ppppppcVar5 = (char ******)local_420;
                  if (-1 < (long)local_410) {
                    ppppppcVar5 = &local_420;
                  }
                  iVar24 = _rename((char *)ppppppcVar39,(char *)ppppppcVar5);
                  if (iVar24 == 0) {
                    std::string::operator=((string *)&DAT_001717d0,(string *)&local_450);
                  }
                }
                local_400 = (undefined1  [8])pcVar47;
                *(undefined8 *)(local_400 + *(long *)(pcVar47 + -0x18)) = uVar44;
                std::filebuf::~filebuf((filebuf *)&_Stack_3f8);
                std::ostream::~ostream((ostream *)local_400);
                std::ios::~ios(aiStack_260);
                ppppppuVar30 = (undefined8 ******)local_450;
                if ((char)bStack_439 < '\0') {
LAB_00059398:
                  operator_delete(ppppppuVar30,CONCAT17(bStack_439,local_440) & 0x7fffffffffffffff);
                }
              }
              local_1c0 = (undefined1  [8])ppppppcVar8;
              *(undefined8 *)(local_1c0 + (long)ppppppcVar8[-3]) = uVar11;
              puStack_1b8 = PTR_vtable_00168480 + 0x10;
              if ((long)uStack_168 < 0) {
                operator_delete(local_178,uStack_168 & 0x7fffffffffffffff);
              }
              std::streambuf::~streambuf((streambuf *)&puStack_1b8);
              std::ostream::~ostream((ostream *)local_1c0);
              std::ios::~ios((ios *)&local_150);
              if ((long)local_428 < 0) {
                operator_delete(local_438,local_428 & 0x7fffffffffffffff);
              }
              if ((long)local_410 < 0) {
                operator_delete(local_420,local_410 & 0x7fffffffffffffff);
              }
            }
            else {
              FUN_0005ba70();
            }
            std::mutex::unlock();
          }
          uVar31 = _objc_autoreleasePoolPush();
          std::mutex::lock();
          puVar36 = DAT_00171710;
          if (-1 < (char)DAT_00171720._7_1_) {
            puVar36 = &DAT_00171710;
          }
          IVar32 = NSString::stringWithUTF8String_
                             ((ID)&_OBJC_CLASS___NSString,"stringWithUTF8String:",puVar36);
          lVar26 = std::chrono::steady_clock::now();
          if (DAT_001718f0 <= lVar26) {
            lVar26 = std::chrono::steady_clock::now();
            DAT_001718f0 = lVar26 + 200000000;
            IVar33 = NSString::stringByAppendingPathComponent_
                               (IVar32,"stringByAppendingPathComponent:",&cf_teleport_state_json);
            IVar33 = NSData::dataWithContentsOfFile_
                               ((ID)&_OBJC_CLASS___NSData,"dataWithContentsOfFile:",IVar33);
            if ((IVar33 == 0) || (IVar34 = NSData::length(IVar33,"length"), IVar34 >> 0xe != 0)) {
              IVar33 = 0;
            }
            else {
              IVar33 = NSJSONSerialization::JSONObjectWithData_options_error_
                                 ((ID)&_OBJC_CLASS___NSJSONSerialization,
                                  "JSONObjectWithData:options:error:",IVar33,0,0);
            }
            IVar34 = NSDictionary::class((ID)&_OBJC_CLASS___NSDictionary,"class");
            IVar34 = _objc_msgSend(IVar33,"isKindOfClass:",IVar34);
            if ((int)IVar34 != 0) {
              DAT_001717e8 = IVar33;
              IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_message);
              IVar35 = NSString::class((ID)&_OBJC_CLASS___NSString,"class");
              IVar35 = _objc_msgSend(IVar34,"isKindOfClass:",IVar35);
              if ((int)IVar35 != 0) {
                IVar34 = _objc_retainAutorelease(IVar34);
                _objc_msgSend(IVar34,"UTF8String");
                std::string::assign((char *)&DAT_001717f0);
                IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_saved_message);
                IVar35 = NSString::class((ID)&_OBJC_CLASS___NSString,"class");
                IVar35 = _objc_msgSend(IVar34,"isKindOfClass:",IVar35);
                if (((int)IVar35 != 0) && (IVar35 = _objc_msgSend(IVar34,"length"), IVar35 != 0)) {
                  local_1b0 = CONCAT17(1,(undefined7)local_1b0);
                  local_1c0._0_2_ = 10;
                  IVar34 = _objc_retainAutorelease(IVar34);
                  _objc_msgSend(IVar34,"UTF8String");
                  puVar36 = (undefined8 *)std::string::append(local_1c0);
                  _Stack_3f8 = puVar36[1];
                  local_400 = (undefined1  [8])*puVar36;
                  uStack_3f0 = puVar36[2];
                  puVar36[1] = 0;
                  puVar36[2] = 0;
                  *puVar36 = 0;
                  pcVar37 = (char *)local_400;
                  if (-1 < (long)uStack_3f0) {
                    pcVar37 = local_400;
                  }
                  std::string::append((char *)&DAT_001717f0,(ulong)pcVar37);
                  if ((long)uStack_3f0 < 0) {
                    operator_delete((void *)local_400,uStack_3f0 & 0x7fffffffffffffff);
                  }
                  if ((long)local_1b0 < 0) {
                    operator_delete((void *)local_1c0,local_1b0 & 0x7fffffffffffffff);
                  }
                }
                IVar33 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_map_mark_message);
                IVar34 = NSString::class((ID)&_OBJC_CLASS___NSString,"class");
                IVar34 = _objc_msgSend(IVar33,"isKindOfClass:",IVar34);
                if (((int)IVar34 != 0) && (IVar34 = _objc_msgSend(IVar33,"length"), IVar34 != 0)) {
                  local_1b0 = CONCAT17(1,(undefined7)local_1b0);
                  local_1c0._0_2_ = 10;
                  IVar33 = _objc_retainAutorelease(IVar33);
                  _objc_msgSend(IVar33,"UTF8String");
                  puVar36 = (undefined8 *)std::string::append(local_1c0);
                  _Stack_3f8 = puVar36[1];
                  local_400 = (undefined1  [8])*puVar36;
                  uStack_3f0 = puVar36[2];
                  puVar36[1] = 0;
                  puVar36[2] = 0;
                  *puVar36 = 0;
                  pcVar37 = (char *)local_400;
                  if (-1 < (long)uStack_3f0) {
                    pcVar37 = local_400;
                  }
                  std::string::append((char *)&DAT_001717f0,(ulong)pcVar37);
                  if ((long)uStack_3f0 < 0) {
                    operator_delete((void *)local_400,uStack_3f0 & 0x7fffffffffffffff);
                  }
                  if ((long)local_1b0 < 0) {
                    operator_delete((void *)local_1c0,local_1b0 & 0x7fffffffffffffff);
                  }
                }
              }
            }
            IVar33 = NSString::stringByAppendingPathComponent_
                               (IVar32,"stringByAppendingPathComponent:",&cf_flight_state_json);
            IVar34 = NSData::dataWithContentsOfFile_
                               ((ID)&_OBJC_CLASS___NSData,"dataWithContentsOfFile:",IVar33);
            IVar33 = 0;
            if (IVar34 != 0) {
              IVar33 = NSData::length(IVar34,"length");
              if (IVar33 >> 0xe == 0) {
                IVar33 = NSJSONSerialization::JSONObjectWithData_options_error_
                                   ((ID)&_OBJC_CLASS___NSJSONSerialization,
                                    "JSONObjectWithData:options:error:",IVar34,0,0);
              }
              else {
                IVar33 = 0;
              }
            }
            if (DAT_001718e9 != '\0') {
              IVar34 = NSDictionary::class((ID)&_OBJC_CLASS___NSDictionary,"class");
              IVar34 = _objc_msgSend(IVar33,"isKindOfClass:",IVar34);
              if ((int)IVar34 != 0) {
                IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_message);
                IVar35 = NSString::class((ID)&_OBJC_CLASS___NSString,"class");
                IVar34 = _objc_msgSend(IVar34,"isKindOfClass:",IVar35);
                if ((int)IVar34 != 0) {
                  IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_message);
                  IVar34 = _objc_retainAutorelease(IVar34);
                  _objc_msgSend(IVar34,"UTF8String");
                  std::string::assign((char *)&DAT_00171808);
                }
                IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_diagnostics);
                IVar35 = NSString::class((ID)&_OBJC_CLASS___NSString,"class");
                IVar34 = _objc_msgSend(IVar34,"isKindOfClass:",IVar35);
                if ((int)IVar34 != 0) {
                  IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_diagnostics);
                  IVar34 = _objc_retainAutorelease(IVar34);
                  _objc_msgSend(IVar34,"UTF8String");
                  std::string::assign((char *)&DAT_00171860);
                }
                IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_updated);
                IVar35 = NSNumber::class((ID)&_OBJC_CLASS___NSNumber,"class");
                IVar35 = _objc_msgSend(IVar34,"isKindOfClass:",IVar35);
                dVar55 = -1.0;
                if ((int)IVar35 != 0) {
                  IVar35 = NSDate::date((ID)&_OBJC_CLASS___NSDate,"date");
                  NSDate::timeIntervalSince1970(IVar35,"timeIntervalSince1970");
                  _objc_msgSend(IVar34,"doubleValue");
                  dVar55 = extraout_d0 - extraout_d0_00;
                }
                IVar33 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_startup);
                IVar33 = _objc_msgSend(IVar33,"boolValue");
                dVar53 = 3.0;
                if ((int)IVar33 == 0) {
                  dVar53 = 1.0;
                }
                if ((dVar55 < 0.0) || (dVar53 < dVar55)) {
                  std::string::assign((char *)&DAT_00171808);
                  std::string::assign((char *)&DAT_00171860);
                }
              }
            }
            IVar33 = NSString::stringByAppendingPathComponent_
                               (IVar32,"stringByAppendingPathComponent:",
                                &cf_feature_runtime_state_json);
            IVar33 = NSData::dataWithContentsOfFile_
                               ((ID)&_OBJC_CLASS___NSData,"dataWithContentsOfFile:",IVar33);
            if ((IVar33 == 0) || (IVar34 = NSData::length(IVar33,"length"), IVar34 >> 0xe != 0)) {
              IVar33 = 0;
            }
            else {
              IVar33 = NSJSONSerialization::JSONObjectWithData_options_error_
                                 ((ID)&_OBJC_CLASS___NSJSONSerialization,
                                  "JSONObjectWithData:options:error:",IVar33,0,0);
            }
            IVar34 = NSDictionary::class((ID)&_OBJC_CLASS___NSDictionary,"class");
            IVar34 = _objc_msgSend(IVar33,"isKindOfClass:",IVar34);
            if ((int)IVar34 == 0) {
              IVar33 = 0;
            }
            DAT_00171858 = IVar33;
            IVar33 = NSString::stringByAppendingPathComponent_
                               (IVar32,"stringByAppendingPathComponent:",&cf_speed_state_json);
            IVar33 = NSData::dataWithContentsOfFile_
                               ((ID)&_OBJC_CLASS___NSData,"dataWithContentsOfFile:",IVar33);
            if ((IVar33 == 0) || (IVar34 = NSData::length(IVar33,"length"), IVar34 >> 0xe != 0)) {
              IVar33 = 0;
            }
            else {
              IVar33 = NSJSONSerialization::JSONObjectWithData_options_error_
                                 ((ID)&_OBJC_CLASS___NSJSONSerialization,
                                  "JSONObjectWithData:options:error:",IVar33,0,0);
            }
            std::string::assign((char *)&DAT_00171820);
            IVar34 = NSDictionary::class((ID)&_OBJC_CLASS___NSDictionary,"class");
            IVar34 = _objc_msgSend(IVar33,"isKindOfClass:",IVar34);
            if ((int)IVar34 != 0) {
              IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_updated);
              IVar35 = NSNumber::class((ID)&_OBJC_CLASS___NSNumber,"class");
              IVar34 = _objc_msgSend(IVar34,"isKindOfClass:",IVar35);
              if ((int)IVar34 != 0) {
                IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_message);
                IVar35 = NSString::class((ID)&_OBJC_CLASS___NSString,"class");
                IVar34 = _objc_msgSend(IVar34,"isKindOfClass:",IVar35);
                if ((int)IVar34 != 0) {
                  IVar34 = NSDate::date((ID)&_OBJC_CLASS___NSDate,"date");
                  NSDate::timeIntervalSince1970(IVar34,"timeIntervalSince1970");
                  IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_updated);
                  _objc_msgSend(IVar34,"doubleValue");
                  if ((0.0 <= extraout_d0_01 - extraout_d0_02) &&
                     (extraout_d0_01 - extraout_d0_02 <= 1.0)) {
                    IVar33 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_message);
                    IVar33 = _objc_retainAutorelease(IVar33);
                    _objc_msgSend(IVar33,"UTF8String");
                    std::string::assign((char *)&DAT_00171820);
                  }
                }
              }
            }
            IVar33 = NSString::stringByAppendingPathComponent_
                               (IVar32,"stringByAppendingPathComponent:",&cf_combat_state_json);
            IVar33 = NSData::dataWithContentsOfFile_
                               ((ID)&_OBJC_CLASS___NSData,"dataWithContentsOfFile:",IVar33);
            if ((IVar33 == 0) || (IVar34 = NSData::length(IVar33,"length"), IVar34 >> 0xd != 0)) {
              IVar33 = 0;
            }
            else {
              IVar33 = NSJSONSerialization::JSONObjectWithData_options_error_
                                 ((ID)&_OBJC_CLASS___NSJSONSerialization,
                                  "JSONObjectWithData:options:error:",IVar33,0,0);
            }
            std::string::assign((char *)&DAT_00171838);
            DAT_00171850 = 0;
            IVar34 = NSDictionary::class((ID)&_OBJC_CLASS___NSDictionary,"class");
            IVar34 = _objc_msgSend(IVar33,"isKindOfClass:",IVar34);
            if ((int)IVar34 != 0) {
              IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_updated);
              IVar35 = NSNumber::class((ID)&_OBJC_CLASS___NSNumber,"class");
              IVar34 = _objc_msgSend(IVar34,"isKindOfClass:",IVar35);
              if ((IVar34 & 1) != 0) {
                IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_auto_message);
                IVar35 = NSString::class((ID)&_OBJC_CLASS___NSString,"class");
                IVar34 = _objc_msgSend(IVar34,"isKindOfClass:",IVar35);
                if ((IVar34 & 1) != 0) {
                  IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_rate_message);
                  IVar35 = NSString::class((ID)&_OBJC_CLASS___NSString,"class");
                  IVar34 = _objc_msgSend(IVar34,"isKindOfClass:",IVar35);
                  if ((int)IVar34 != 0) {
                    IVar34 = NSDate::date((ID)&_OBJC_CLASS___NSDate,"date");
                    NSDate::timeIntervalSince1970(IVar34,"timeIntervalSince1970");
                    IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_updated);
                    _objc_msgSend(IVar34,"doubleValue");
                    if ((0.0 <= extraout_d0_03 - extraout_d0_04) &&
                       (extraout_d0_03 - extraout_d0_04 <= 1.0)) {
                      DAT_00171850 = IVar33;
                      IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_auto_message);
                      IVar34 = _objc_retainAutorelease(IVar34);
                      pcVar37 = (char *)_objc_msgSend(IVar34,"UTF8String");
                      puVar38 = (undefined1 *)_strlen(pcVar37);
                      if ((undefined1 *)0x7fffffffffffffef < puVar38) {
                    /* WARNING: Subroutine does not return */
                        FUN_0004dc80(local_1c0);
                      }
                      if ((undefined1 *)((long)&MACH_HEADER.sizeofcmds + 2) < puVar38) {
                        uVar27 = ((ulong)puVar38 | 0xf) + 1;
                        ppppppcVar39 = operator_new(uVar27);
                        local_1b0 = uVar27 | 0x8000000000000000;
                        local_1c0 = (undefined1  [8])ppppppcVar39;
                        puStack_1b8 = puVar38;
LAB_0005a9b8:
                        _memmove(ppppppcVar39,pcVar37,(size_t)puVar38);
                      }
                      else {
                        local_1b0 = CONCAT17((char)puVar38,(undefined7)local_1b0);
                        ppppppcVar39 = (char ******)local_1c0;
                        if (puVar38 != (undefined1 *)0x0) goto LAB_0005a9b8;
                      }
                      *(char *)((long)ppppppcVar39 + (long)puVar38) = '\0';
                      puVar36 = (undefined8 *)std::string::append(local_1c0);
                      _Stack_3f8 = puVar36[1];
                      local_400 = (undefined1  [8])*puVar36;
                      uStack_3f0 = puVar36[2];
                      puVar36[1] = 0;
                      puVar36[2] = 0;
                      *puVar36 = 0;
                      IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_rate_message);
                      IVar34 = _objc_retainAutorelease(IVar34);
                      _objc_msgSend(IVar34,"UTF8String");
                      puVar36 = (undefined8 *)std::string::append(local_400);
                      pvVar51 = (void *)*puVar36;
                      uVar27 = puVar36[2];
                      uVar54 = puVar36[1];
                      puVar36[1] = 0;
                      puVar36[2] = 0;
                      *puVar36 = 0;
                      if ((long)DAT_00171848 < 0) {
                        operator_delete(DAT_00171838,DAT_00171848 & 0x7fffffffffffffff);
                      }
                      DAT_00171838 = pvVar51;
                      _DAT_00171840 = uVar54;
                      DAT_00171848 = uVar27;
                      if ((long)uStack_3f0 < 0) {
                        operator_delete((void *)local_400,uStack_3f0 & 0x7fffffffffffffff);
                      }
                      if ((long)local_1b0 < 0) {
                        operator_delete((void *)local_1c0,local_1b0 & 0x7fffffffffffffff);
                      }
                      IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_ammo_message);
                      IVar35 = NSString::class((ID)&_OBJC_CLASS___NSString,"class");
                      IVar34 = _objc_msgSend(IVar34,"isKindOfClass:",IVar35);
                      if ((int)IVar34 != 0) {
                        local_1b0 = CONCAT17(1,(undefined7)local_1b0);
                        local_1c0._0_2_ = 10;
                        IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_ammo_message);
                        IVar34 = _objc_retainAutorelease(IVar34);
                        _objc_msgSend(IVar34,"UTF8String");
                        puVar36 = (undefined8 *)std::string::append(local_1c0);
                        _Stack_3f8 = puVar36[1];
                        local_400 = (undefined1  [8])*puVar36;
                        uStack_3f0 = puVar36[2];
                        puVar36[1] = 0;
                        puVar36[2] = 0;
                        *puVar36 = 0;
                        pcVar37 = (char *)local_400;
                        if (-1 < (long)uStack_3f0) {
                          pcVar37 = local_400;
                        }
                        std::string::append((char *)&DAT_00171838,(ulong)pcVar37);
                        if ((long)uStack_3f0 < 0) {
                          operator_delete((void *)local_400,uStack_3f0 & 0x7fffffffffffffff);
                        }
                        if ((long)local_1b0 < 0) {
                          operator_delete((void *)local_1c0,local_1b0 & 0x7fffffffffffffff);
                        }
                      }
                      IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_error);
                      IVar35 = NSString::class((ID)&_OBJC_CLASS___NSString,"class");
                      IVar34 = _objc_msgSend(IVar34,"isKindOfClass:",IVar35);
                      if ((IVar34 & 1) != 0) {
                        IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_error);
                        IVar34 = _objc_msgSend(IVar34,"length");
                        if (IVar34 != 0) {
                          local_1b0 = CONCAT17(1,(undefined7)local_1b0);
                          local_1c0._0_2_ = 10;
                          IVar33 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_error);
                          IVar33 = _objc_retainAutorelease(IVar33);
                          _objc_msgSend(IVar33,"UTF8String");
                          puVar36 = (undefined8 *)std::string::append(local_1c0);
                          _Stack_3f8 = puVar36[1];
                          local_400 = (undefined1  [8])*puVar36;
                          uStack_3f0 = puVar36[2];
                          puVar36[1] = 0;
                          puVar36[2] = 0;
                          *puVar36 = 0;
                          pcVar37 = (char *)local_400;
                          if (-1 < (long)uStack_3f0) {
                            pcVar37 = local_400;
                          }
                          std::string::append((char *)&DAT_00171838,(ulong)pcVar37);
                          if ((long)uStack_3f0 < 0) {
                            operator_delete((void *)local_400,uStack_3f0 & 0x7fffffffffffffff);
                          }
                          if ((long)local_1b0 < 0) {
                            operator_delete((void *)local_1c0,local_1b0 & 0x7fffffffffffffff);
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
            IVar33 = NSString::stringByAppendingPathComponent_
                               (IVar32,"stringByAppendingPathComponent:",&cf_ammo_state_json);
            IVar33 = NSData::dataWithContentsOfFile_
                               ((ID)&_OBJC_CLASS___NSData,"dataWithContentsOfFile:",IVar33);
            if ((IVar33 == 0) || (IVar34 = NSData::length(IVar33,"length"), 0xfff < IVar34)) {
              IVar33 = 0;
            }
            else {
              IVar33 = NSJSONSerialization::JSONObjectWithData_options_error_
                                 ((ID)&_OBJC_CLASS___NSJSONSerialization,
                                  "JSONObjectWithData:options:error:",IVar33,0,0);
            }
            if (DAT_00171878 == 0) {
              IVar34 = NSDictionary::class((ID)&_OBJC_CLASS___NSDictionary,"class");
              IVar34 = _objc_msgSend(IVar33,"isKindOfClass:",IVar34);
              if ((int)IVar34 != 0) {
                IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_id);
                IVar35 = NSString::class((ID)&_OBJC_CLASS___NSString,"class");
                IVar34 = _objc_msgSend(IVar34,"isKindOfClass:",IVar35);
                if ((int)IVar34 != 0) {
                  IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_id);
                  IVar34 = _objc_msgSend(IVar34,"isEqual:",DAT_00171888);
                  if ((int)IVar34 == 0) {
                    IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_message);
                    IVar35 = NSString::class((ID)&_OBJC_CLASS___NSString,"class");
                    IVar34 = _objc_msgSend(IVar34,"isKindOfClass:",IVar35);
                    if ((IVar34 & 1) != 0) {
                      if (DAT_00171880 != 0) {
                        IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_id);
                        IVar34 = _objc_msgSend(IVar34,"isEqual:",DAT_00171880);
                        if ((int)IVar34 == 0) goto LAB_0005a22c;
                      }
                      IVar34 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_message);
                      IVar34 = _objc_retainAutorelease(IVar34);
                      _objc_msgSend(IVar34,"UTF8String");
                      std::string::assign((char *)&DAT_00171890);
                      DAT_00171888 = _objc_msgSend(IVar33,"objectForKeyedSubscript:",&cf_id);
                      DAT_00171880 = 0;
                    }
                  }
                }
              }
            }
LAB_0005a22c:
            if ((DAT_00171880 != 0) &&
               (lVar26 = std::chrono::steady_clock::now(), DAT_001718a8 <= lVar26)) {
              DAT_00171880 = 0;
              std::string::assign((char *)&DAT_00171890);
            }
            if (DAT_00171878 != 0) {
              iVar24 = FUN_0003eefc(2);
              if (iVar24 == 0) {
                std::string::assign((char *)&DAT_00171890);
                DAT_00171880 = 0;
              }
              else {
                IVar33 = NSJSONSerialization::dataWithJSONObject_options_error_
                                   ((ID)&_OBJC_CLASS___NSJSONSerialization,
                                    "dataWithJSONObject:options:error:",DAT_00171878,0,0);
                IVar32 = NSString::stringByAppendingPathComponent_
                                   (IVar32,"stringByAppendingPathComponent:",&cf_ammo_request_json);
                IVar32 = NSJSONSerialization::writeToFile_atomically_
                                   (IVar33,"writeToFile:atomically:",IVar32,1);
                if ((IVar32 & 1) == 0) {
                  std::string::assign((char *)&DAT_00171890);
                  DAT_00171880 = 0;
                }
              }
              DAT_00171878 = 0;
            }
          }
          std::mutex::unlock();
          _objc_autoreleasePoolPop(uVar31);
          if ((0.0 < fVar16) && (0.0 < fVar17)) {
            std::mutex::lock();
            puVar36 = DAT_00171740;
            if (DAT_001718d0 != '\0') {
              dVar55 = (double)lVar25 / 1000000000.0;
              if ((((0x7fe < ((ulong)dVar55 >> 0x34 & 0x7ff)) || (DAT_00171758 < 0.0)) ||
                  (dVar55 < DAT_00171758)) || (0.1 <= dVar55 - DAT_00171758)) {
                if (DAT_00171740 == DAT_00171748) {
                  DAT_00171748 = DAT_00171740;
                }
                else {
                  puVar50 = DAT_00171748 + -0x21;
                  do {
                    if (*(char *)((long)puVar50 + 0x17) < '\0') {
                      operator_delete((void *)*puVar50,puVar50[2] & 0x7fffffffffffffff);
                    }
                    puVar46 = puVar50 + -1;
                    puVar50 = puVar50 + -0x22;
                  } while (puVar46 != puVar36);
                  DAT_00171748 = puVar36;
                  std::mutex::lock();
                  puVar36 = DAT_00171760;
                  if (DAT_00171760 != DAT_00171768) {
                    puVar50 = DAT_00171768 + -0x21;
                    do {
                      if (*(char *)((long)puVar50 + 0x17) < '\0') {
                        operator_delete((void *)*puVar50,puVar50[2] & 0x7fffffffffffffff);
                      }
                      puVar46 = puVar50 + -1;
                      puVar50 = puVar50 + -0x22;
                    } while (puVar46 != puVar36);
                  }
                  DAT_00171768 = puVar36;
                  DAT_0016c590 = -1.0;
                  DAT_001718b0 = DAT_001718b0 + 1;
                  std::mutex::unlock();
                }
              }
              bVar15 = DAT_00171720._7_1_;
              sVar4 = DAT_00171718;
              if (-1 < (char)DAT_00171720._7_1_) {
                sVar4 = (ulong)DAT_00171720._7_1_;
              }
              puVar38 = (undefined1 *)(sVar4 + 0x12);
              if ((undefined1 *)0x7fffffffffffffef < puVar38) {
                    /* WARNING: Subroutine does not return */
                FUN_0004dc80(&local_420);
              }
              if (puVar38 < (undefined1 *)((long)&MACH_HEADER.sizeofcmds + 3)) {
                puStack_418 = (undefined1 *)0x0;
                local_420 = (char *****)0x0;
                ppppppcVar39 = &local_420;
                local_410 = (long)puVar38 << 0x38;
                if (sVar4 != 0) goto LAB_0005a5b0;
              }
              else {
                uVar27 = ((ulong)puVar38 | 0xf) + 1;
                ppppppcVar39 = operator_new(uVar27);
                local_410 = uVar27 | 0x8000000000000000;
                local_420 = (char *****)ppppppcVar39;
                puStack_418 = puVar38;
LAB_0005a5b0:
                puVar36 = DAT_00171710;
                if (-1 < (char)bVar15) {
                  puVar36 = &DAT_00171710;
                }
                _memmove(ppppppcVar39,puVar36,sVar4);
              }
              builtin_strncpy((char *)((long)ppppppcVar39 + sVar4),"/.surface_data.bin",0x13);
              uStack_388._0_4_ = 0;
              uStack_388._4_4_ = 0;
              local_390._0_4_ = 0;
              local_390._4_4_ = 0;
              _Stack_378 = 0;
              _Stack_380 = 0;
              lStack_3a8 = 0;
              local_3b0 = 0;
              bStack_398 = 0;
              local_3a0 = (undefined1 *)0x0;
              lStack_3c8 = 0;
              local_3d0 = 0;
              lStack_3b8 = 0;
              _Stack_3c0 = 0;
              uStack_3e8._0_4_ = 0;
              uStack_3e8._4_4_ = 0;
              uStack_3f0 = 0;
              lStack_3d8 = 0;
              _Stack_3e0 = 0;
              _Stack_3f8 = 0;
              local_400 = (undefined1  [8])0x0;
              ppppppcVar39 = (char ******)local_420;
              if (-1 < (long)local_410) {
                ppppppcVar39 = &local_420;
              }
              pFVar40 = _fopen((char *)ppppppcVar39,"rb");
              bVar15 = DAT_00171720._7_1_;
              pFVar41 = pFVar40;
              if (pFVar40 == (FILE *)0x0) {
                sVar4 = DAT_00171718;
                if (-1 < (char)DAT_00171720._7_1_) {
                  sVar4 = (ulong)DAT_00171720._7_1_;
                }
                puVar38 = (undefined1 *)(sVar4 + 8);
                if ((undefined1 *)0x7fffffffffffffef < puVar38) {
                    /* WARNING: Subroutine does not return */
                  FUN_0004dc80(local_1c0);
                }
                if (puVar38 < (undefined1 *)((long)&MACH_HEADER.sizeofcmds + 3)) {
                  puStack_1b8 = (undefined1 *)0x0;
                  local_1c0 = (undefined1  [8])0x0;
                  ppppppcVar39 = (char ******)local_1c0;
                  local_1b0 = (long)puVar38 << 0x38;
                  if (sVar4 != 0) goto LAB_0005a6b0;
                }
                else {
                  uVar27 = ((ulong)puVar38 | 0xf) + 1;
                  ppppppcVar39 = operator_new(uVar27);
                  local_1b0 = uVar27 | 0x8000000000000000;
                  local_1c0 = (undefined1  [8])ppppppcVar39;
                  puStack_1b8 = puVar38;
LAB_0005a6b0:
                  puVar36 = DAT_00171710;
                  if (-1 < (char)bVar15) {
                    puVar36 = &DAT_00171710;
                  }
                  _memmove(ppppppcVar39,puVar36,sVar4);
                }
                builtin_strncpy((char *)((long)ppppppcVar39 + sVar4),"/esp.txt",9);
                if ((long)local_410 < 0) {
                  operator_delete(local_420,local_410 & 0x7fffffffffffffff);
                }
                puStack_418 = puStack_1b8;
                local_420 = (char *****)local_1c0;
                local_410 = local_1b0;
                auVar6 = local_1c0;
                if (-1 < (long)local_1b0) {
                  auVar6 = (undefined1  [8])&local_420;
                }
                pFVar41 = _fopen((char *)auVar6,"rb");
                if (pFVar41 != (FILE *)0x0) goto LAB_0005a740;
              }
              else {
LAB_0005a740:
                iVar24 = _fileno(pFVar41);
                iVar24 = _fstat(iVar24,(stat *)local_400);
                if ((iVar24 == 0) && ((undefined1 *)0xffffffffffdfffff < local_3a0 + -0x200001)) {
                  if (((DAT_00171918 & 1) == 0) &&
                     (iVar24 = ___cxa_guard_acquire(&DAT_00171918), iVar24 != 0)) {
                    DAT_00171914 = 0.0;
                    DAT_00171910 = 0.0;
                    ___cxa_guard_release(&DAT_00171918);
                  }
                  if (((DAT_00171928 & 1) == 0) &&
                     (iVar24 = ___cxa_guard_acquire(&DAT_00171928), iVar24 != 0)) {
                    DAT_00171924 = 0.0;
                    DAT_00171920 = 0.0;
                    ___cxa_guard_release(&DAT_00171928);
                  }
                  puVar38 = local_3a0;
                  if ((((bool)DAT_00171930 == (pFVar40 != (FILE *)0x0)) &&
                      (DAT_001718f8 == _Stack_3f8)) && (DAT_00171900 == local_3d0)) {
                    bVar21 = DAT_00171908 != lStack_3c8;
                  }
                  else {
                    bVar21 = true;
                  }
                  if (((DAT_00171910 == fVar16) && (DAT_00171914 == fVar17)) &&
                     (DAT_00171920 == fVar13)) {
                    bVar22 = bVar21;
                    if (DAT_00171924 != fVar14) {
                      bVar22 = true;
                    }
                    if (bVar22 == false) goto LAB_0005af74;
                  }
                  if ((undefined1 *)0x7fffffffffffffef < local_3a0) {
                    /* WARNING: Subroutine does not return */
                    FUN_0004dc80(&local_438);
                  }
                  if ((undefined1 *)((long)&MACH_HEADER.sizeofcmds + 2) < local_3a0) {
                    uVar27 = ((ulong)local_3a0 | 0xf) + 1;
                    ppppppcVar39 = operator_new(uVar27);
                    local_428 = uVar27 | 0x8000000000000000;
                    local_430 = puVar38;
                    local_438 = (char *****)ppppppcVar39;
LAB_0005a874:
                    _bzero(ppppppcVar39,(size_t)puVar38);
                  }
                  else {
                    local_428 = CONCAT17((char)local_3a0,(undefined7)local_428);
                    ppppppcVar39 = &local_438;
                    if (local_3a0 != (undefined1 *)0x0) goto LAB_0005a874;
                  }
                  *(char *)((long)ppppppcVar39 + (long)puVar38) = '\0';
                  ppppppcVar39 = (char ******)local_438;
                  if (-1 < (long)(char)local_428._7_1_) {
                    ppppppcVar39 = &local_438;
                  }
                  puVar38 = local_430;
                  if (-1 < (long)local_428) {
                    puVar38 = (undefined1 *)(long)(char)local_428._7_1_;
                  }
                  puVar42 = (undefined1 *)_fread(ppppppcVar39,1,(size_t)puVar38,pFVar41);
                  uVar43 = (uint)(char)local_428._7_1_;
                  puVar38 = local_430;
                  if (-1 < (int)uVar43) {
                    puVar38 = (undefined1 *)(ulong)local_428._7_1_;
                  }
                  if (puVar42 == puVar38) {
                    uStack_148._0_4_ = 0;
                    uStack_148._4_4_ = 0;
                    local_150 = (undefined *)0x0;
                    _Stack_138 = 0;
                    _Stack_140 = 0;
                    uStack_168 = 0;
                    local_170 = 0;
                    local_158 = 0;
                    local_160 = (undefined1 *)0x0;
                    lStack_188 = 0;
                    local_190 = 0;
                    local_178 = (void *)0x0;
                    _Stack_180 = 0;
                    uStack_1a8._0_4_ = 0;
                    uStack_1a8._4_4_ = 0;
                    local_1b0 = 0;
                    lStack_198 = 0;
                    _Stack_1a0 = 0;
                    puStack_1b8 = (undefined1 *)0x0;
                    local_1c0 = (undefined1  [8])0x0;
                    iVar24 = _fileno(pFVar41);
                    iVar24 = _fstat(iVar24,(stat *)local_1c0);
                    if (((iVar24 == 0) && (local_160 == local_3a0)) &&
                       ((local_190 == local_3d0 && (lStack_188 == lStack_3c8)))) {
                      puVar38 = (undefined1 *)(ulong)local_428._7_1_;
                      uVar43 = (uint)(char)local_428._7_1_;
                      puVar42 = (undefined1 *)(ulong)uVar43;
                      if (pFVar40 != (FILE *)0x0) {
                        uVar27 = (ulong)((int)uVar43 < 0);
                        puVar48 = local_430;
                        if ((int)uVar43 >= 0) {
                          puVar48 = puVar38;
                        }
                        if (puVar48 != (undefined1 *)0x0) {
                          puVar48 = (undefined1 *)0x0;
                          do {
                            ppppppcVar39 = (char ******)local_438;
                            if ((int)uVar27 == 0) {
                              ppppppcVar39 = &local_438;
                            }
                            *(byte *)((long)ppppppcVar39 + (long)puVar48) =
                                 *(byte *)((long)ppppppcVar39 + (long)puVar48) ^ 0x5a;
                            puVar48 = puVar48 + 1;
                            puVar42 = (undefined1 *)(long)(char)local_428._7_1_;
                            uVar27 = (ulong)puVar42 >> 0x3f;
                            puVar7 = local_430;
                            if (-1 < (long)local_428) {
                              puVar7 = puVar42;
                            }
                            puVar38 = puVar42;
                          } while (puVar48 < puVar7);
                        }
                      }
                      puVar48 = local_430;
                      ppppppcVar39 = (char ******)local_438;
                      if (-1 < (int)puVar42) {
                        puVar48 = puVar38;
                        ppppppcVar39 = &local_438;
                      }
                      iVar24 = FUN_00064110(fVar16,fVar17,fVar13,fVar14,dVar55,&DAT_00171740,
                                            ppppppcVar39,puVar48,bVar21);
                      if (iVar24 != 0) {
                        DAT_001718f8 = _Stack_3f8;
                        DAT_00171908 = lStack_3c8;
                        DAT_00171900 = local_3d0;
                        DAT_00171910 = fVar16;
                        DAT_00171914 = fVar17;
                        DAT_00171920 = fVar13;
                        DAT_00171924 = fVar14;
                        DAT_00171930 = pFVar40 != (FILE *)0x0;
                        std::mutex::lock();
                        FUN_00065dd8(&DAT_00171760,DAT_00171740,DAT_00171748);
                        FUN_0005ca44(dVar55,&DAT_00171760,0);
                        DAT_00171778._0_4_ = fVar16;
                        DAT_00171778._4_4_ = fVar17;
                        DAT_00171780._0_4_ = fVar13;
                        DAT_00171780._4_4_ = fVar14;
                        if (bVar21 != false) {
                          DAT_0016c590 = dVar55;
                        }
                        DAT_001718b0 = DAT_001718b0 + 1;
                        std::mutex::unlock();
                      }
                    }
                    uVar43 = (uint)local_428._7_1_;
                  }
                  if ((uVar43 >> 7 & 1) != 0) {
                    operator_delete(local_438,local_428 & 0x7fffffffffffffff);
                  }
                }
LAB_0005af74:
                _fclose(pFVar41);
              }
              if ((long)local_410 < 0) {
                operator_delete(local_420,local_410 & 0x7fffffffffffffff);
              }
            }
            std::mutex::unlock();
          }
        }
      }
      local_400 = (undefined1  [8])0xb71b00;
      std::this_thread::sleep_for((duration *)local_400);
    } while ((DAT_001718d1 & 1) != 0);
  }
  if (*(long *)PTR____stack_chk_guard_00168028 == local_b8) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

