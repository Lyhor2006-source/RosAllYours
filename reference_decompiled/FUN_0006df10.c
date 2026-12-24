
/* WARNING: Function: _objc_claimAutoreleasedReturnValue replaced with injection: _objc_retain_fixup
    */
/* WARNING: Function: _objc_release replaced with injection: _objc_release_fixup */
/* WARNING: Function: _objc_retain replaced with injection: _objc_retain_fixup */

void FUN_0006df10(undefined1 param_1 [16],double param_2,double param_3,double param_4)

{
  byte bVar1;
  ID IVar2;
  undefined8 uVar3;
  ulong uVar4;
  ID IVar5;
  ID IVar6;
  cfstringStruct *pcVar7;
  double extraout_d0;
  double extraout_d0_00;
  CGRect CVar8;
  CGRect CVar9;
  undefined *local_70;
  undefined8 uStack_68;
  code *local_60;
  undefined *puStack_58;
  ID local_50;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_00168028;
  IVar2 = UIApplication::sharedApplication((ID)&_OBJC_CLASS___UIApplication,"sharedApplication");
  IVar2 = UIApplication::applicationState(IVar2,"applicationState");
  uVar3 = 0;
  if (IVar2 != 0) {
    if (*(long *)PTR____stack_chk_guard_00168028 == local_48) {
      FUN_0006dac0(&cf_waiting_foreground,&cf___);
      return;
    }
    goto LAB_0006e41c;
  }
  uVar3 = FUN_000707cc(0);
  if ((int)uVar3 != 0) {
    if (*(long *)PTR____stack_chk_guard_00168028 == local_48) {
      _dispatch_async(PTR___dispatch_main_q_001681b0,&PTR___NSConcreteGlobalBlock_00169bb0);
      return;
    }
    goto LAB_0006e41c;
  }
  uVar4 = FUN_00044168();
  FUN_0005b63c();
  IVar2 = FUN_0006e480();
  if (IVar2 == 0) {
    FUN_0006dac0(&cf_waiting_game_window,&cf___);
  }
  else if (DAT_00171958 == 0) {
    IVar5 = _MTLCreateSystemDefaultDevice();
    if (IVar5 == 0) {
      pcVar7 = &cf_metal_unavailable;
    }
    else {
      IVar6 = _objc_alloc(&objc::class_t::MTKSurfaceCompositorView);
      _objc_msgSend(IVar2,"bounds");
      CVar9.field0_0x0.field1_0x8 = param_2;
      CVar9.field0_0x0.field0_0x0 = extraout_d0_00;
      CVar9.field1_0x10.field1_0x8 = param_4;
      CVar9.field1_0x10.field0_0x0 = param_3;
      DAT_00171958 = MTKSurfaceCompositorView::initWithFrame_device_
                               (IVar6,"initWithFrame:device:",CVar9,IVar5);
      if (DAT_00171958 != 0) goto LAB_0006e020;
      pcVar7 = &cf_overlay_initialization_failed;
    }
    FUN_0006dac0(pcVar7,&cf___);
  }
  else {
LAB_0006e020:
    if (DAT_00171960 == 0) {
      IVar5 = _objc_alloc(&objc::class_t::UICompositionHostContainer);
      _objc_msgSend(IVar2,"bounds");
      CVar8.field0_0x0.field1_0x8 = param_2;
      CVar8.field0_0x0.field0_0x0 = extraout_d0;
      CVar8.field1_0x10.field1_0x8 = param_4;
      CVar8.field1_0x10.field0_0x0 = param_3;
      DAT_00171960 = UICompositionHostContainer::initWithFrame_(IVar5,"initWithFrame:",CVar8);
      UICompositionHostContainer::setContent_(DAT_00171960,"setContent:",DAT_00171958);
    }
    IVar5 = _objc_msgSend(DAT_00171960,"superview");
    if (IVar5 != IVar2) {
      _objc_msgSend(DAT_00171960,"removeFromSuperview");
      _objc_msgSend(IVar2,"bounds");
      _objc_msgSend(DAT_00171960,"setFrame:");
      _objc_msgSend(IVar2,"addSubview:",DAT_00171960);
    }
    bVar1 = DAT_0016c351;
    if (DAT_00171960 != 0) {
      IVar5 = _objc_msgSend(DAT_00171960,"applyCaptureProtection:",(ulong)DAT_0016c351);
      DAT_0016c3db = (undefined1)IVar5;
      DAT_0016c3dc = bVar1;
      if ((int)IVar5 == 0) {
        DAT_0016c3dc = 0;
      }
    }
    IVar5 = _objc_msgSend(IVar2,"subviews");
    IVar5 = _objc_msgSend(IVar5,"lastObject");
    if (IVar5 != DAT_00171960) {
      local_70 = PTR___NSConcreteGlobalBlock_001685b8;
      uStack_68 = 0xd0800000;
      local_60 = FUN_0006eae4;
      puStack_58 = &DAT_001694f8;
      local_50 = IVar2;
      UIView::performWithoutAnimation_
                ((ID)&_OBJC_CLASS___UIView,"performWithoutAnimation:",&local_70);
    }
    _objc_msgSend(DAT_00171958,"setHidden:",0);
    if ((uVar4 & 1) == 0) {
      FUN_0006dac0(&cf_authorization_unavailable,&cf___);
      IVar2 = _objc_msgSend(DAT_00171958,"menu_blur");
      _objc_msgSend(IVar2,"setHidden:",1);
    }
    else {
      if (DAT_00171970 == 0) {
        DAT_00171970 = FUN_0006eafc(DAT_00171958,"handleMenuGesture:",DAT_00171958);
      }
      IVar5 = _objc_msgSend(DAT_00171970,"view");
      if (IVar5 != IVar2) {
        IVar5 = _objc_msgSend(DAT_00171970,"view");
        _objc_msgSend(IVar5,"removeGestureRecognizer:",DAT_00171970);
        _objc_msgSend(IVar2,"addGestureRecognizer:",DAT_00171970);
      }
      if ((DAT_00171990 & 1) == 0) {
        _objc_msgSend(DAT_00171958,"setMenuVisible:",1);
        DAT_00171990 = 1;
      }
      _objc_msgSend(IVar2,"class");
      _NSStringFromClass();
      IVar2 = NSString::stringWithFormat_
                        ((ID)&_OBJC_CLASS___NSString,"stringWithFormat:",
                         &cf_Window____gestureattached_automaticfirstopeningrequested);
      FUN_0006dac0(&cf_attached,IVar2);
    }
  }
  uVar3 = 0;
  if (*(long *)PTR____stack_chk_guard_00168028 == local_48) {
    return;
  }
LAB_0006e41c:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(uVar3);
}

