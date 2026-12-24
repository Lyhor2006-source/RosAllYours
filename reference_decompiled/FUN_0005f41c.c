
/* WARNING: Removing unreachable block (ram,0x0005fc28) */
/* WARNING: Removing unreachable block (ram,0x0005fc40) */
/* WARNING: Type propagation algorithm not settling */

ulong FUN_0005f41c(undefined8 *param_1,long param_2)

{
  CC_LONG len;
  char cVar1;
  byte bVar2;
  string *psVar3;
  code *pcVar4;
  int iVar5;
  long lVar6;
  ulong uVar7;
  ulong uVar8;
  size_t sVar9;
  long *******ppppppplVar10;
  undefined8 *******pppppppuVar11;
  undefined8 *puVar12;
  ulong uVar13;
  ulong *puVar14;
  undefined8 *******pppppppuVar15;
  long *plVar16;
  long *plVar17;
  undefined8 uVar18;
  CC_LONG CVar19;
  uint uVar20;
  undefined8 *puVar21;
  long lVar22;
  char *pcVar23;
  void *pvVar24;
  char *local_3d8;
  undefined8 local_3d0;
  ulong uStack_3c8;
  ulong local_3c0;
  long local_3b8;
  undefined8 *******local_3b0;
  ulong uStack_3a8;
  undefined8 uStack_3a0;
  undefined8 *******local_390;
  ulong uStack_388;
  undefined8 local_380;
  undefined8 *******local_378;
  ulong local_370;
  ulong local_368;
  undefined8 *******local_360;
  ulong uStack_358;
  undefined8 local_350;
  undefined8 *******local_348;
  string **ppsStack_340;
  void **local_338;
  void *local_330;
  undefined8 local_328;
  ulong uStack_320;
  string *local_318;
  string *local_310;
  string *local_308;
  undefined8 *******local_300;
  ulong uStack_2f8;
  ulong local_2f0;
  long *******local_2e0;
  ulong uStack_2d8;
  undefined8 local_2d0;
  undefined8 *******local_2c0;
  ulong uStack_2b8;
  ulong local_2b0;
  undefined8 uStack_2a8;
  long local_78;
  
  local_78 = *(long *)PTR____stack_chk_guard_00168028;
  iVar5 = FUN_0003eefc(2);
  if ((((iVar5 != 0) && (iVar5 = FUN_00070314(), iVar5 != 0)) &&
      (lVar6 = FUN_0007011c(), lVar6 != 0)) && (lVar6 = FUN_00070754(), lVar6 != 0)) {
    FUN_000716a0();
    iVar5 = FUN_00073ff4();
    if (iVar5 != 0) {
      FUN_000716a0();
      uVar7 = FUN_0007c660();
      if ((uVar7 >> 0x20 != 0) && (uVar8 = FUN_0007011c(), uVar7 != uVar8)) {
        lVar6 = 0;
        local_300 = (undefined8 *******)0x0;
        uStack_2f8 = 0;
        local_2f0 = 0;
        local_348 = &local_300;
        ppsStack_340 = &local_318;
        local_338 = &local_330;
        local_318 = (string *)0x0;
        local_310 = (string *)0x0;
        local_308 = (string *)0x0;
        local_330 = (void *)0x0;
        local_328 = 0;
        uStack_320 = 0;
        do {
          uVar7 = *(ulong *)((long)&DAT_001693b0 + lVar6);
          if (0x7fffffffffffffef < uVar7) {
                    /* WARNING: Subroutine does not return */
            FUN_0004dc80(&local_360);
          }
          pvVar24 = *(void **)((long)&PTR_DAT_001693a8 + lVar6);
          if (uVar7 < 0x17) {
            local_350 = CONCAT17((char)uVar7,(undefined7)local_350);
            pppppppuVar15 = &local_360;
            if (uVar7 != 0) goto LAB_0005f5cc;
          }
          else {
            uVar8 = (uVar7 | 0xf) + 1;
            pppppppuVar15 = operator_new(uVar8);
            local_350 = uVar8 | 0x8000000000000000;
            local_360 = pppppppuVar15;
            uStack_358 = uVar7;
LAB_0005f5cc:
            _memmove(pppppppuVar15,pvVar24,uVar7);
          }
          *(undefined1 *)((long)pppppppuVar15 + uVar7) = 0;
          uStack_2b8 = 0;
          local_2c0 = (undefined8 *******)0x0;
          uStack_2a8 = 0;
          local_2b0 = 0;
          CVar19 = (CC_LONG)(char)local_350._7_1_;
          pppppppuVar15 = local_360;
          if (-1 < (int)CVar19) {
            pppppppuVar15 = &local_360;
          }
          len = (CC_LONG)uStack_358;
          if (-1 < (int)CVar19) {
            len = CVar19;
          }
          _CC_SHA256(pppppppuVar15,len,(uchar *)&local_2c0);
          lVar22 = 0;
          local_378 = (undefined8 *******)0x0;
          local_370 = 0;
          local_368 = 0;
          do {
            _snprintf((char *)&local_2e0,3,"%02x");
            std::string::append((char *)&local_378);
            lVar22 = lVar22 + 1;
          } while (lVar22 != 0x20);
          pcVar23 = *(char **)((long)&PTR_s_f2fa43b85e897be96e6d02fb7da328fd_001693a0 + lVar6);
          sVar9 = _strlen(pcVar23);
          uVar7 = local_370;
          if (-1 < (long)local_368) {
            uVar7 = local_368 >> 0x38;
          }
          if (sVar9 != uVar7) {
LAB_0005fab0:
            FUN_0006f9e8();
            local_2e0 = operator_new(0x30);
            local_2d0 = 0x8000000000000030;
            uStack_2d8 = 0x2a;
            local_2e0[1] = (long ******)0x74726f7070757320;
            *local_2e0 = (long ******)0x6c616e7265747845;
            local_2e0[3] = (long ******)0x6874206d6f726620;
            local_2e0[2] = (long ******)0x7372656666696420;
            builtin_strncpy((char *)((long)local_2e0 + 0x22)," build: ",8);
            builtin_strncpy((char *)((long)local_2e0 + 0x1a),"rom this",8);
            *(char *)((long)local_2e0 + 0x2a) = '\0';
            puVar21 = (undefined8 *)std::string::append((char *)&local_2e0);
            puVar12 = (undefined8 *)*puVar21;
            uVar7 = puVar21[2];
            lVar6 = puVar21[1];
            puVar21[1] = 0;
            puVar21[2] = 0;
            *puVar21 = 0;
            if ((long)DAT_0016c400 < 0) {
              operator_delete(DAT_0016c3f0,DAT_0016c400 & 0x7fffffffffffffff);
            }
            goto LAB_0005fb40;
          }
          if (sVar9 != 0) {
            if (sVar9 == 0xffffffffffffffff) {
              FUN_0005eb44(&local_378);
                    /* WARNING: Does not return */
              pcVar4 = (code *)SoftwareBreakpoint(1,0x60594);
              (*pcVar4)();
            }
            pppppppuVar15 = local_378;
            if (-1 < (long)local_368) {
              pppppppuVar15 = &local_378;
            }
            iVar5 = _memcmp(pppppppuVar15,pcVar23,sVar9);
            if (iVar5 != 0) goto LAB_0005fab0;
          }
          pcVar23 = *(char **)((long)&PTR_s_hariki_support_py_rsc_00169398 + lVar6);
          sVar9 = _strlen(pcVar23);
          if (0x7fffffffffffffef < sVar9) {
                    /* WARNING: Subroutine does not return */
            FUN_0004dc80(&local_2e0);
          }
          if (sVar9 < 0x17) {
            local_2d0 = CONCAT17((char)sVar9,(undefined7)local_2d0);
            ppppppplVar10 = (long *******)&local_2e0;
            if (sVar9 != 0) goto LAB_0005f6f8;
          }
          else {
            uVar7 = (sVar9 | 0xf) + 1;
            ppppppplVar10 = operator_new(uVar7);
            local_2d0 = uVar7 | 0x8000000000000000;
            local_2e0 = ppppppplVar10;
            uStack_2d8 = sVar9;
LAB_0005f6f8:
            _memmove(ppppppplVar10,pcVar23,sVar9);
          }
          *(char *)((long)ppppppplVar10 + sVar9) = '\0';
          uVar7 = uStack_2d8;
          if ((local_2d0 & 0x8000000000000000) == 0) {
            uVar7 = local_2d0 >> 0x38;
          }
          if ((4 < uVar7) &&
             (iVar5 = std::string::compare((ulong)&local_2e0,uVar7 - 4,(char *)&MACH_HEADER.cputype)
             , iVar5 == 0)) {
            local_390 = (undefined8 *******)0x0;
            uStack_388 = 0;
            local_380 = 0;
            uVar7 = FUN_00062fbc(&local_360,pcVar23,&local_390);
            if ((uVar7 & 1) == 0) {
              FUN_0006f9e8();
              std::string::assign((char *)&DAT_0016c3f0);
            }
            else {
              uVar20 = (uint)(char)local_350._7_1_;
              uVar7 = uStack_358;
              if (-1 < (int)uVar20) {
                uVar7 = (ulong)local_350._7_1_;
              }
              if (uVar7 != 0) {
                pppppppuVar15 = local_360;
                if (-1 < (int)uVar20) {
                  pppppppuVar15 = &local_360;
                }
                do {
                  *(undefined1 *)pppppppuVar15 = 0;
                  uVar7 = uVar7 - 1;
                  pppppppuVar15 = (undefined8 *******)((long)pppppppuVar15 + 1);
                } while (uVar7 != 0);
                uVar20 = (uint)local_350._7_1_;
              }
              if ((uVar20 >> 7 & 1) != 0) {
                *(undefined1 *)local_360 = 0;
                uStack_358 = 0;
                if ((long)local_350 < 0) {
                  operator_delete(local_360,local_350 & 0x7fffffffffffffff);
                }
              }
              uStack_358 = uStack_388;
              local_360 = local_390;
              local_350 = local_380;
              local_380 = local_380 & 0xffffffffffffff;
              local_390 = (undefined8 *******)((ulong)local_390 & 0xffffffffffffff00);
              pppppppuVar11 = operator_new(0x100010);
              uStack_3a0 = 0x8000000000100010;
              uStack_3a8 = 0x100000;
              local_3b0 = pppppppuVar11;
              _bzero(pppppppuVar11,0x100001);
              local_3b8 = 0x100000;
              pppppppuVar15 = local_360;
              local_3c0 = uStack_358;
              if (-1 < (long)local_350) {
                pppppppuVar15 = &local_360;
                local_3c0 = local_350 >> 0x38;
              }
              iVar5 = _uncompress2(pppppppuVar11,&local_3b8,pppppppuVar15,&local_3c0);
              uVar20 = (uint)(char)local_350._7_1_;
              if ((iVar5 == 0) && (local_3b8 != 0)) {
                uVar7 = uStack_358;
                if (-1 < (int)uVar20) {
                  uVar7 = (ulong)local_350._7_1_;
                }
                if (local_3c0 == uVar7) {
                  std::string::resize((ulong)&local_3b0,(char)local_3b8);
                  uVar20 = (uint)(char)local_350._7_1_;
                  if (-1 < (int)uVar20) {
                    uStack_358 = (ulong)local_350._7_1_;
                  }
                  if (uStack_358 != 0) {
                    pppppppuVar15 = local_360;
                    if (-1 < (int)uVar20) {
                      pppppppuVar15 = &local_360;
                    }
                    do {
                      *(undefined1 *)pppppppuVar15 = 0;
                      uStack_358 = uStack_358 - 1;
                      pppppppuVar15 = (undefined8 *******)((long)pppppppuVar15 + 1);
                    } while (uStack_358 != 0);
                    uVar20 = (uint)local_350._7_1_;
                  }
                  if ((uVar20 >> 7 & 1) != 0) {
                    *(undefined1 *)local_360 = 0;
                    uStack_358 = 0;
                    if ((long)local_350 < 0) {
                      operator_delete(local_360,local_350 & 0x7fffffffffffffff);
                    }
                  }
                  uStack_358 = uStack_3a8;
                  local_360 = local_3b0;
                  local_350 = uStack_3a0;
                  uStack_3a0 = uStack_3a0 & 0xffffffffffffff;
                  local_3b0 = (undefined8 *******)((ulong)local_3b0 & 0xffffffffffffff00);
                  cVar1 = (char)uStack_2d8;
                  if ((local_2d0 & 0x8000000000000000) == 0) {
                    cVar1 = local_2d0._7_1_;
                  }
                  std::string::resize((ulong)&local_2e0,cVar1 + -4);
                  if ((long)uStack_3a0 < 0) {
                    operator_delete(local_3b0,uStack_3a0 & 0x7fffffffffffffff);
                  }
                  if ((long)local_380 < 0) {
                    operator_delete(local_390,local_380 & 0x7fffffffffffffff);
                  }
                  goto LAB_0005f938;
                }
              }
              uVar7 = uStack_358;
              if (-1 < (int)uVar20) {
                uVar7 = (ulong)local_350._7_1_;
              }
              if (uVar7 != 0) {
                pppppppuVar15 = local_360;
                if (-1 < (int)uVar20) {
                  pppppppuVar15 = &local_360;
                }
                do {
                  *(undefined1 *)pppppppuVar15 = 0;
                  uVar7 = uVar7 - 1;
                  pppppppuVar15 = (undefined8 *******)((long)pppppppuVar15 + 1);
                } while (uVar7 != 0);
                uVar20 = (uint)local_350._7_1_;
              }
              if ((uVar20 >> 7 & 1) == 0) {
                local_360 = (undefined8 *******)((ulong)local_360 & 0xffffffffffffff00);
                local_350 = local_350 & 0xffffffffffffff;
              }
              else {
                *(undefined1 *)local_360 = 0;
                uStack_358 = 0;
              }
              uVar20 = (uint)(char)uStack_3a0._7_1_;
              uVar7 = uStack_3a8;
              if (-1 < (int)uVar20) {
                uVar7 = (ulong)uStack_3a0._7_1_;
              }
              if (uVar7 != 0) {
                pppppppuVar15 = local_3b0;
                if (-1 < (int)uVar20) {
                  pppppppuVar15 = &local_3b0;
                }
                do {
                  *(undefined1 *)pppppppuVar15 = 0;
                  uVar7 = uVar7 - 1;
                  pppppppuVar15 = (undefined8 *******)((long)pppppppuVar15 + 1);
                } while (uVar7 != 0);
                uVar20 = (uint)uStack_3a0._7_1_;
              }
              if ((uVar20 >> 7 & 1) == 0) {
                local_3b0 = (undefined8 *******)((ulong)local_3b0 & 0xffffffffffffff00);
                uStack_3a0 = uStack_3a0 & 0xffffffffffffff;
              }
              else {
                *(undefined1 *)local_3b0 = 0;
                uStack_3a8 = 0;
              }
              local_3d8 = operator_new(0x20);
              uStack_3c8 = 0x8000000000000020;
              local_3d0 = 0x18;
              builtin_strncpy(local_3d8,"Invalid packed support: ",0x19);
              puVar12 = (undefined8 *)std::string::append((char *)&local_3d8);
              puVar21 = (undefined8 *)*puVar12;
              uVar7 = puVar12[2];
              lVar6 = puVar12[1];
              puVar12[1] = 0;
              puVar12[2] = 0;
              *puVar12 = 0;
              if ((long)DAT_0016c400 < 0) {
                operator_delete(DAT_0016c3f0,DAT_0016c400 & 0x7fffffffffffffff);
              }
              DAT_0016c3f0 = puVar21;
              DAT_0016c3f8 = lVar6;
              DAT_0016c400 = uVar7;
              if ((long)uStack_3c8 < 0) {
                operator_delete(local_3d8,uStack_3c8 & 0x7fffffffffffffff);
              }
              if ((long)uStack_3a0 < 0) {
                operator_delete(local_3b0,uStack_3a0 & 0x7fffffffffffffff);
              }
            }
            puVar12 = DAT_0016c3f0;
            lVar6 = DAT_0016c3f8;
            uVar7 = DAT_0016c400;
            if ((long)local_380 < 0) {
              operator_delete(local_390,local_380 & 0x7fffffffffffffff);
              puVar12 = DAT_0016c3f0;
              lVar6 = DAT_0016c3f8;
              uVar7 = DAT_0016c400;
            }
LAB_0005fb40:
            DAT_0016c400 = uVar7;
            DAT_0016c3f8 = lVar6;
            DAT_0016c3f0 = puVar12;
            if ((long)local_2d0 < 0) {
              operator_delete(local_2e0,local_2d0 & 0x7fffffffffffffff);
            }
            if ((long)local_368 < 0) {
              operator_delete(local_378,local_368 & 0x7fffffffffffffff);
            }
            if ((long)local_350 < 0) {
              operator_delete(local_360,local_350 & 0x7fffffffffffffff);
            }
            goto LAB_0005fbd4;
          }
LAB_0005f938:
          psVar3 = local_310;
          uVar7 = uStack_2d8;
          if (-1 < (long)local_2d0) {
            uVar7 = local_2d0 >> 0x38;
          }
          if (uVar7 == 0xd) {
            ppppppplVar10 = local_2e0;
            if (-1 < (long)local_2d0) {
              ppppppplVar10 = (long *******)&local_2e0;
            }
            if (*ppppppplVar10 != (long ******)0x74736566696e616d ||
                *(long *)((long)ppppppplVar10 + 5) != 0x6e6f736a2e747365) goto LAB_0005fa1c;
          }
          else {
            if (uVar7 == 0x11) {
              ppppppplVar10 = local_2e0;
              if (-1 < (long)local_2d0) {
                ppppppplVar10 = (long *******)&local_2e0;
              }
              if ((*(char *)(ppppppplVar10 + 2) == 'y' &&
                  ppppppplVar10[1] == (long ******)0x702e74726f707075) &&
                  *ppppppplVar10 == (long ******)0x735f696b69726168) {
                if ((long)local_2f0 < 0) {
                  operator_delete(local_300,local_2f0 & 0x7fffffffffffffff);
                }
                uStack_2f8 = uStack_358;
                local_300 = local_360;
                local_2f0 = local_350;
                local_350 = local_350 & 0xffffffffffffff;
                local_360 = (undefined8 *******)((ulong)local_360 & 0xffffffffffffff00);
                goto LAB_0005fa68;
              }
            }
LAB_0005fa1c:
            if (local_310 < local_308) {
              std::string::string(local_310,(string *)&local_2e0);
              *(ulong *)(psVar3 + 0x20) = uStack_358;
              *(undefined8 ********)(psVar3 + 0x18) = local_360;
              *(ulong *)(psVar3 + 0x28) = local_350;
              uStack_358 = 0;
              local_350 = 0;
              local_360 = (undefined8 *******)0x0;
              local_310 = psVar3 + 0x30;
            }
            else {
              FUN_00063ac4(&local_318,&local_2e0,&local_360);
            }
          }
LAB_0005fa68:
          if ((long)local_2d0 < 0) {
            operator_delete(local_2e0,local_2d0 & 0x7fffffffffffffff);
          }
          if ((long)local_368 < 0) {
            operator_delete(local_378,local_368 & 0x7fffffffffffffff);
          }
          if ((long)local_350 < 0) {
            operator_delete(local_360,local_350 & 0x7fffffffffffffff);
          }
          lVar6 = lVar6 + 0x20;
        } while (lVar6 != 0x40);
        uVar7 = uStack_2f8;
        if ((local_2f0 & 0x8000000000000000) == 0) {
          uVar7 = local_2f0 >> 0x38;
        }
        if ((uVar7 == 0) || (local_318 != local_310)) {
          std::string::assign((char *)&DAT_0016c3f0);
LAB_0005fbd4:
          uVar7 = 0;
        }
        else {
          local_360 = (undefined8 *******)0x0;
          uStack_358 = 0;
          local_350 = 0;
          lVar6 = param_1[1];
          if (-1 < *(char *)((long)param_1 + 0x17)) {
            lVar6 = (long)*(char *)((long)param_1 + 0x17);
          }
          for (; lVar6 != 0; lVar6 = lVar6 + -1) {
            _snprintf((char *)&local_2c0,5,"\\x%02x");
            std::string::append((char *)&local_360);
          }
          local_378 = (undefined8 *******)0x0;
          local_370 = 0;
          local_368 = 0;
          lVar6 = *(long *)(param_2 + 8);
          if (-1 < *(char *)(param_2 + 0x17)) {
            lVar6 = (long)*(char *)(param_2 + 0x17);
          }
          for (; lVar6 != 0; lVar6 = lVar6 + -1) {
            _snprintf((char *)&local_2c0,5,"\\x%02x");
            std::string::append((char *)&local_378);
          }
          std::operator+("_RAACHEAT_DIR = \'",(string *)&local_360);
          puVar12 = (undefined8 *)std::string::append((char *)&local_3d8);
          uStack_3a8 = puVar12[1];
          local_3b0 = (undefined8 *******)*puVar12;
          uStack_3a0 = puVar12[2];
          puVar12[1] = 0;
          puVar12[2] = 0;
          *puVar12 = 0;
          pppppppuVar15 = local_378;
          if (-1 < (long)local_368) {
            pppppppuVar15 = &local_378;
          }
          puVar12 = (undefined8 *)std::string::append((char *)&local_3b0,(ulong)pppppppuVar15);
          uStack_388 = puVar12[1];
          local_390 = (undefined8 *******)*puVar12;
          local_380 = puVar12[2];
          puVar12[1] = 0;
          puVar12[2] = 0;
          *puVar12 = 0;
          puVar12 = (undefined8 *)std::string::append((char *)&local_390);
          uStack_2d8 = puVar12[1];
          local_2e0 = (long *******)*puVar12;
          local_2d0 = puVar12[2];
          puVar12[1] = 0;
          puVar12[2] = 0;
          *puVar12 = 0;
          puVar12 = (undefined8 *)std::string::append((char *)&local_2e0);
          uStack_2b8 = puVar12[1];
          local_2c0 = (undefined8 *******)*puVar12;
          local_2b0 = puVar12[2];
          puVar12[1] = 0;
          puVar12[2] = 0;
          *puVar12 = 0;
          puVar12 = (undefined8 *)std::string::append((char *)&local_2c0);
          pvVar24 = (void *)*puVar12;
          uVar7 = puVar12[2];
          uVar18 = puVar12[1];
          puVar12[1] = 0;
          puVar12[2] = 0;
          *puVar12 = 0;
          if ((long)uStack_320 < 0) {
            operator_delete(local_330,uStack_320 & 0x7fffffffffffffff);
          }
          local_330 = pvVar24;
          local_328 = uVar18;
          uStack_320 = uVar7;
          if ((long)local_2b0 < 0) {
            operator_delete(local_2c0,local_2b0 & 0x7fffffffffffffff);
          }
          if ((long)local_2d0 < 0) {
            operator_delete(local_2e0,local_2d0 & 0x7fffffffffffffff);
          }
          if ((long)local_380 < 0) {
            operator_delete(local_390,local_380 & 0x7fffffffffffffff);
          }
          if ((long)uStack_3a0 < 0) {
            operator_delete(local_3b0,uStack_3a0 & 0x7fffffffffffffff);
          }
          if ((long)uStack_3c8 < 0) {
            operator_delete(local_3d8,uStack_3c8 & 0x7fffffffffffffff);
          }
          uVar7 = 0;
          do {
            while( true ) {
              uVar8 = uStack_2f8;
              if ((local_2f0 & 0x8000000000000000) == 0) {
                uVar8 = local_2f0 >> 0x38;
              }
              if (uVar8 <= uVar7) goto LAB_0005ffec;
              uVar13 = std::string::find('\0',10);
              uVar8 = uVar13 - uVar7;
              if (uVar13 == 0xffffffffffffffff) {
                uVar8 = 0xffffffffffffffff;
              }
              std::string::string((string *)&local_390,(string *)&local_300,uVar7,uVar8,
                                  (allocator *)&local_300);
              puVar12 = (undefined8 *)std::string::insert((ulong)&local_390,(char *)0x0);
              uStack_2d8 = puVar12[1];
              local_2e0 = (long *******)*puVar12;
              local_2d0 = puVar12[2];
              puVar12[1] = 0;
              puVar12[2] = 0;
              *puVar12 = 0;
              puVar14 = (ulong *)std::string::append((char *)&local_2e0);
              uStack_2b8 = puVar14[1];
              local_2c0 = (undefined8 *******)*puVar14;
              local_2b0 = puVar14[2];
              puVar14[1] = 0;
              puVar14[2] = 0;
              *puVar14 = 0;
              pppppppuVar15 = local_2c0;
              if (-1 < (long)local_2b0) {
                pppppppuVar15 = &local_2c0;
              }
              std::string::append((char *)&local_330,(ulong)pppppppuVar15);
              if ((long)local_2b0 < 0) break;
              if ((long)local_2d0 < 0) goto LAB_0005fec8;
LAB_0005ffcc:
              if ((long)local_380 < 0) goto LAB_0005ffd4;
LAB_0005fee0:
              uVar7 = uVar13 + 1;
              if (0xfffffffffffffffe < uVar13) goto LAB_0005ffec;
            }
            operator_delete(local_2c0,local_2b0 & 0x7fffffffffffffff);
            if (-1 < (long)local_2d0) goto LAB_0005ffcc;
LAB_0005fec8:
            operator_delete(local_2e0,local_2d0 & 0x7fffffffffffffff);
            if (-1 < (long)local_380) goto LAB_0005fee0;
LAB_0005ffd4:
            operator_delete(local_390,local_380 & 0x7fffffffffffffff);
            uVar7 = uVar13 + 1;
          } while (uVar13 != 0xffffffffffffffff);
LAB_0005ffec:
          std::string::append((char *)&local_330);
          bVar2 = *(byte *)((long)param_1 + 0x17);
          sVar9 = param_1[1];
          if (-1 < (char)bVar2) {
            sVar9 = (ulong)bVar2;
          }
          uVar7 = sVar9 + 0x13;
          if (0x7fffffffffffffef < uVar7) {
                    /* WARNING: Subroutine does not return */
            FUN_0004dc80(&local_2c0);
          }
          if (uVar7 < 0x17) {
            uStack_2b8 = 0;
            local_2c0 = (undefined8 *******)0x0;
            pppppppuVar15 = &local_2c0;
            local_2b0 = uVar7 << 0x38;
            if (sVar9 != 0) goto LAB_000601bc;
          }
          else {
            uVar8 = (uVar7 | 0xf) + 1;
            pppppppuVar15 = operator_new(uVar8);
            local_2b0 = uVar8 | 0x8000000000000000;
            local_2c0 = pppppppuVar15;
            uStack_2b8 = uVar7;
LAB_000601bc:
            puVar12 = (void *)*param_1;
            if (-1 < (char)bVar2) {
              puVar12 = param_1;
            }
            _memmove(pppppppuVar15,puVar12,sVar9);
          }
          builtin_strncpy((char *)((long)pppppppuVar15 + sVar9),"/.runtime_stage.bin",0x14);
          uVar7 = FUN_0006099c(&local_330,&DAT_0016c3f0,&local_2c0,1);
          if ((long)local_2b0 < 0) {
            operator_delete(local_2c0,local_2b0 & 0x7fffffffffffffff);
          }
          if ((uVar7 & 1) == 0) {
            puVar12 = DAT_0016c3f0;
            if (-1 < (long)DAT_0016c400._7_1_) {
              puVar12 = &DAT_0016c3f0;
            }
            lVar6 = DAT_0016c3f8;
            if (-1 < (long)DAT_0016c400) {
              lVar6 = (long)DAT_0016c400._7_1_;
            }
            if (0x13 < lVar6) {
              plVar17 = (long *)((long)puVar12 + lVar6);
              puVar21 = puVar12;
              do {
                plVar16 = _memchr(puVar21,0x69,lVar6 - 0x13);
                if (plVar16 == (long *)0x0) break;
                if ((*plVar16 == 0x696c616974696e69 && plVar16[1] == 0x66206e6f6974617a) &&
                    (int)plVar16[2] == 0x746c7561) {
                  if ((long)plVar16 - (long)puVar12 != -1 && plVar16 != plVar17) {
                    FUN_0005d358(&local_2e0,param_1,"/payload-error.txt");
                    FUN_0006335c(&local_2c0,&local_2e0,8);
                    if ((long)local_2d0 < 0) {
                      operator_delete(local_2e0,local_2d0 & 0x7fffffffffffffff);
                    }
                    local_2e0 = (long *******)0x0;
                    uStack_2d8 = 0;
                    local_2d0 = 0;
                    local_390 = (undefined8 *******)0x0;
                    uStack_388 = 0;
                    local_380 = 0;
                    while( true ) {
                      std::ios_base::getloc();
                      plVar17 = (long *)std::locale::use_facet((id *)&local_3b0);
                      uVar18 = (**(code **)(*plVar17 + 0x38))(plVar17,10);
                      std::locale::~locale((locale *)&local_3b0);
                      plVar17 = (long *)FUN_00063da0(&local_2c0,&local_2e0,uVar18);
                      if ((*(byte *)((long)plVar17 + *(long *)(*plVar17 + -0x18) + 0x20) & 5) != 0)
                      break;
                      uVar8 = uStack_2d8;
                      if ((local_2d0 & 0x8000000000000000) == 0) {
                        uVar8 = local_2d0 >> 0x38;
                      }
                      if (uVar8 != 0) {
                        std::string::operator=((string *)&local_390,(string *)&local_2e0);
                      }
                    }
                    uVar20 = (uint)(char)local_380._7_1_;
                    uVar8 = uStack_388;
                    if (-1 < (int)uVar20) {
                      uVar8 = (ulong)local_380._7_1_;
                    }
                    if (uVar8 != 0) {
                      std::string::string((string *)&local_3d8,(string *)&local_390,0,500,
                                          (allocator *)&local_390);
                      puVar12 = (undefined8 *)std::string::insert((ulong)&local_3d8,(char *)0x0);
                      uStack_3a8 = puVar12[1];
                      local_3b0 = (undefined8 *******)*puVar12;
                      uStack_3a0 = puVar12[2];
                      puVar12[1] = 0;
                      puVar12[2] = 0;
                      *puVar12 = 0;
                      pppppppuVar15 = local_3b0;
                      if (-1 < (long)uStack_3a0) {
                        pppppppuVar15 = &local_3b0;
                      }
                      std::string::append((char *)&DAT_0016c3f0,(ulong)pppppppuVar15);
                      if ((long)uStack_3a0 < 0) {
                        operator_delete(local_3b0,uStack_3a0 & 0x7fffffffffffffff);
                      }
                      if ((long)uStack_3c8 < 0) {
                        operator_delete(local_3d8,uStack_3c8 & 0x7fffffffffffffff);
                      }
                      uVar20 = (uint)local_380._7_1_;
                    }
                    if ((uVar20 >> 7 & 1) != 0) {
                      operator_delete(local_390,local_380 & 0x7fffffffffffffff);
                    }
                    if ((long)local_2d0 < 0) {
                      operator_delete(local_2e0,local_2d0 & 0x7fffffffffffffff);
                    }
                    FUN_00063470(&local_2c0);
                  }
                  break;
                }
                puVar21 = (undefined8 *)((long)plVar16 + 1);
                lVar6 = (long)plVar17 - (long)puVar21;
              } while (0x13 < lVar6);
            }
          }
          else {
            std::string::assign((char *)&DAT_0016c3f0);
          }
          if ((long)local_368 < 0) {
            operator_delete(local_378,local_368 & 0x7fffffffffffffff);
          }
          if ((long)local_350 < 0) {
            operator_delete(local_360,local_350 & 0x7fffffffffffffff);
          }
        }
        FUN_00063f50(&local_348);
        if ((long)uStack_320 < 0) {
          operator_delete(local_330,uStack_320 & 0x7fffffffffffffff);
        }
        if (local_318 != (string *)0x0) {
          for (; local_318 != local_310; local_310 = local_310 + -0x30) {
          }
          local_310 = local_318;
          operator_delete(local_318,(long)local_308 - (long)local_318);
        }
        if ((long)local_2f0 < 0) {
          operator_delete(local_300,local_2f0 & 0x7fffffffffffffff);
        }
        goto LAB_0005f4bc;
      }
    }
  }
  std::string::assign((char *)&DAT_0016c3f0);
  uVar7 = 0;
LAB_0005f4bc:
  if (*(long *)PTR____stack_chk_guard_00168028 == local_78) {
    return uVar7;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

