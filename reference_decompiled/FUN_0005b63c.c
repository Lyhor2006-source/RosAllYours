
/* WARNING: Function: _objc_release replaced with injection: _objc_release_fixup */
/* WARNING: Function: _objc_claimAutoreleasedReturnValue replaced with injection: _objc_retain_fixup
    */

void FUN_0005b63c(int param_1)

{
  undefined8 *puVar1;
  int iVar2;
  long lVar3;
  ulong uVar4;
  ID self;
  ID IVar5;
  ulong uVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  
  if ((((param_1 != 0) && ((DAT_00171931 & 1) == 0)) && (iVar2 = FUN_0003eefc(2), iVar2 != 0)) &&
     (((iVar2 = FUN_00070314(), iVar2 != 0 && (lVar3 = FUN_0007011c(), lVar3 != 0)) &&
      (lVar3 = FUN_00070754(), lVar3 != 0)))) {
    FUN_000716a0();
    iVar2 = FUN_00073ff4();
    if (iVar2 != 0) {
      FUN_000716a0();
      uVar4 = FUN_0007c660();
      if (uVar4 >> 0x20 != 0) {
        uVar6 = FUN_0007011c();
        if (((uVar4 != uVar6 ^ DAT_001718d0) & 1) == 0) {
          return;
        }
        DAT_001718d0 = uVar4 != uVar6;
        if ((bool)DAT_001718d0) {
          return;
        }
        goto LAB_0005b6b4;
      }
    }
  }
  if ((DAT_001718d0 & 1) == 0) {
    return;
  }
  DAT_001718d0 = false;
LAB_0005b6b4:
  std::mutex::lock();
  DAT_00171878 = 0;
  DAT_00171880 = 0;
  DAT_001717e8 = 0;
  DAT_00171858 = 0;
  std::string::assign((char *)&DAT_001717f0);
  uVar4 = DAT_00171718;
  if ((DAT_00171720._7_1_ & 0x80) == 0) {
    uVar4 = (ulong)DAT_00171720._7_1_;
  }
  if (uVar4 != 0) {
    self = NSFileManager::defaultManager((ID)&_OBJC_CLASS___NSFileManager,"defaultManager");
    puVar1 = DAT_00171710;
    if (-1 < (char)DAT_00171720._7_1_) {
      puVar1 = &DAT_00171710;
    }
    IVar5 = NSString::stringWithUTF8String_
                      ((ID)&_OBJC_CLASS___NSString,"stringWithUTF8String:",puVar1);
    IVar5 = NSString::stringByAppendingPathComponent_
                      (IVar5,"stringByAppendingPathComponent:",&cf_teleport_request_json);
    NSFileManager::removeItemAtPath_error_(self,"removeItemAtPath:error:",IVar5,0);
  }
  std::mutex::unlock();
  std::mutex::lock();
  puVar1 = DAT_00171740;
  if (DAT_00171740 != (undefined8 *)0x0) {
    if (DAT_00171740 != DAT_00171748) {
      puVar8 = DAT_00171748 + -0x21;
      do {
        if (*(char *)((long)puVar8 + 0x17) < '\0') {
          operator_delete((void *)*puVar8,puVar8[2] & 0x7fffffffffffffff);
        }
        puVar7 = puVar8 + -1;
        puVar8 = puVar8 + -0x22;
      } while (puVar7 != puVar1);
    }
    DAT_00171748 = puVar1;
    operator_delete(DAT_00171740,DAT_00171750 - (long)DAT_00171740);
  }
  DAT_00171740 = (undefined8 *)0x0;
  DAT_00171748 = (undefined8 *)0x0;
  DAT_00171750 = 0;
  DAT_00171758 = 0xbff0000000000000;
  std::mutex::lock();
  puVar1 = DAT_00171760;
  if (DAT_00171760 != DAT_00171768) {
    puVar8 = DAT_00171768 + -0x21;
    do {
      if (*(char *)((long)puVar8 + 0x17) < '\0') {
        operator_delete((void *)*puVar8,puVar8[2] & 0x7fffffffffffffff);
      }
      puVar7 = puVar8 + -1;
      puVar8 = puVar8 + -0x22;
    } while (puVar7 != puVar1);
  }
  DAT_00171768 = puVar1;
  DAT_0016c590 = 0xbff0000000000000;
  DAT_001718b0 = DAT_001718b0 + 1;
  std::mutex::unlock();
  std::mutex::unlock();
  return;
}

