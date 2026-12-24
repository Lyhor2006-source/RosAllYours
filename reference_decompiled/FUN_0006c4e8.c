
/* WARNING: Function: _objc_retain replaced with injection: _objc_retain_fixup */
/* WARNING: Function: _objc_claimAutoreleasedReturnValue replaced with injection: _objc_retain_fixup
    */
/* WARNING: Function: _objc_release replaced with injection: _objc_release_fixup */
/* Function Stack Size: 0x18 bytes */

void MTKSurfaceCompositorView::drawInMTKView_(ID param_1,SEL param_2,ID param_3)

{
  byte bVar1;
  byte bVar2;
  bool bVar3;
  int iVar4;
  bool bVar5;
  undefined8 uVar6;
  ID IVar7;
  ulong uVar8;
  long lVar9;
  ID IVar10;
  ID IVar11;
  ID self;
  ulong uVar12;
  ID IVar13;
  undefined8 uVar14;
  undefined8 *puVar15;
  byte bVar16;
  code *pcVar17;
  uint uVar18;
  float fVar19;
  double extraout_d0;
  undefined8 extraout_d0_00;
  float fVar20;
  double dVar21;
  float fVar22;
  double in_d2;
  double dVar23;
  float fVar24;
  double in_d3;
  double dVar25;
  double dVar26;
  undefined8 local_e0 [5];
  undefined8 auStack_b8 [5];
  long local_90;
  
  local_90 = *(long *)PTR____stack_chk_guard_00168028;
  uVar6 = _objc_autoreleasePoolPush(param_3);
  IVar7 = UIApplication::sharedApplication((ID)&_OBJC_CLASS___UIApplication,"sharedApplication");
  IVar7 = UIApplication::applicationState(IVar7,"applicationState");
  if (IVar7 != 0) goto LAB_0006cdc4;
  uVar8 = FUN_00070314(0);
  if ((uVar8 & 1) == 0) {
    FUN_0005b63c(0);
    IVar7 = menu_blur(param_1,"menu_blur");
    _objc_msgSend(IVar7,"setHidden:",1);
    DAT_0016c394 = 0;
    resetInput(param_1,"resetInput");
    _dispatch_async(PTR___dispatch_main_q_001681b0,&PTR___NSConcreteGlobalBlock_00169bb0);
    goto LAB_0006cdc4;
  }
  iVar4 = FUN_00044168();
  if ((((iVar4 == 0) || (iVar4 = FUN_00070314(), iVar4 == 0)) ||
      (lVar9 = FUN_0007011c(), lVar9 == 0)) || (lVar9 = FUN_00070754(), lVar9 == 0)) {
LAB_0006c5b8:
    bVar3 = false;
  }
  else {
    FUN_000716a0();
    iVar4 = FUN_00073ff4();
    if (iVar4 == 0) goto LAB_0006c5b8;
    FUN_000716a0();
    uVar8 = FUN_0007c660();
    if (uVar8 >> 0x20 == 0) goto LAB_0006c5b8;
    uVar12 = FUN_0007011c();
    bVar3 = uVar8 != uVar12;
  }
  FUN_0005b63c(bVar3);
  if (bVar3 == false) {
    IVar7 = menu_blur(param_1,"menu_blur");
    _objc_msgSend(IVar7,"setHidden:",1);
    DAT_0016c394 = 0;
  }
  IVar7 = _objc_msgSend(param_3,"currentRenderPassDescriptor");
  IVar10 = _objc_msgSend(param_3,"currentDrawable");
  if (((IVar7 == 0) || (IVar10 == 0)) ||
     ((_objc_msgSend(param_3,"bounds"), in_d2 <= 0.0 ||
      (_objc_msgSend(param_3,"bounds"), in_d3 <= 0.0)))) goto LAB_0006cdc4;
  IVar11 = _objc_msgSend(IVar7,"colorAttachments");
  IVar11 = _objc_msgSend(IVar11,"objectAtIndexedSubscript:",0);
  _objc_msgSend(IVar11,"setLoadAction:",2);
  IVar11 = _objc_msgSend(IVar7,"colorAttachments");
  IVar11 = _objc_msgSend(IVar11,"objectAtIndexedSubscript:",0);
  _objc_msgSend(IVar11,"setStoreAction:",1);
  IVar11 = _objc_msgSend(IVar7,"colorAttachments");
  IVar11 = _objc_msgSend(IVar11,"objectAtIndexedSubscript:",0);
  dVar23 = 0.0;
  dVar25 = 0.0;
  _objc_msgSend(IVar11,"setClearColor:",0,0);
  IVar11 = command_queue(param_1,"command_queue");
  IVar11 = _objc_msgSend(IVar11,"commandBuffer");
  if ((IVar11 == 0) ||
     (self = _objc_msgSend(IVar11,"renderCommandEncoderWithDescriptor:",IVar7), self == 0))
  goto LAB_0006cdc4;
  CATransaction::begin((ID)&_OBJC_CLASS___CATransaction,"begin");
  CATransaction::setDisableActions_((ID)&_OBJC_CLASS___CATransaction,"setDisableActions:",1);
  lVar9 = FUN_00007b54();
  _objc_msgSend(param_3,"bounds");
  dVar26 = dVar23;
  _objc_msgSend(param_3,"bounds");
  dVar21 = (double)(ulong)(uint)(float)dVar25;
  *(float *)(lVar9 + 8) = (float)dVar23;
  *(float *)(lVar9 + 0xc) = (float)dVar25;
  _objc_msgSend(param_3,"drawableSize");
  _objc_msgSend(param_3,"bounds");
  _objc_msgSend(param_3,"drawableSize");
  _objc_msgSend(param_3,"bounds");
  *(float *)(lVar9 + 0xb8) = (float)(extraout_d0 / dVar26);
  *(float *)(lVar9 + 0xbc) = (float)(dVar21 / dVar25);
  dVar23 = (double)_CACurrentMediaTime();
  dVar25 = last_frame(param_1,"last_frame");
  if (dVar25 <= 0.0) {
    fVar19 = 0.016666668;
  }
  else {
    dVar25 = last_frame(param_1,"last_frame");
    dVar25 = (double)NEON_fminnm(dVar23 - dVar25,0x3fb999999999999a);
    if (dVar25 <= 0.001) {
      dVar25 = 0.001;
    }
    fVar19 = (float)dVar25;
  }
  *(float *)(lVar9 + 0x10) = fVar19;
  setLast_frame_(param_1,"setLast_frame:",dVar23);
  fVar22 = *(float *)(lVar9 + 0xb8);
  fVar24 = *(float *)(lVar9 + 0xbc);
  FUN_0005d440(*(undefined4 *)(lVar9 + 8),*(undefined4 *)(lVar9 + 0xc),fVar22,fVar24);
  FUN_0003c3a4(IVar7);
  FUN_00008a70();
  fVar20 = *(float *)(lVar9 + 0xc);
  fVar19 = (float)FUN_0006b694(*(undefined4 *)(lVar9 + 8),fVar20,&DAT_0016c3cc);
  if (((bVar3 & DAT_0016c394) != 0) && (IVar7 = _objc_msgSend(param_1,"superview"), IVar7 != 0)) {
    IVar7 = menu_blur(param_1,"menu_blur");
    IVar7 = _objc_msgSend(IVar7,"superview");
    IVar13 = _objc_msgSend(param_1,"superview");
    if (IVar7 == IVar13) {
      IVar7 = _objc_msgSend(param_1,"superview");
      dVar23 = (double)fVar20;
      dVar25 = (double)fVar22;
      dVar26 = (double)fVar24;
      _objc_msgSend(param_1,"convertRect:toView:",(double)fVar19,dVar23,dVar25,dVar26,IVar7);
      IVar7 = menu_blur(param_1,"menu_blur");
      _objc_msgSend(IVar7,"frame");
      uVar8 = _CGRectEqualToRect();
      if ((uVar8 & 1) == 0) {
        IVar7 = menu_blur(param_1,"menu_blur");
        _objc_msgSend(IVar7,"setFrame:",extraout_d0_00,dVar23,dVar25,dVar26);
      }
    }
  }
  bVar2 = DAT_0016c394;
  IVar7 = _objc_msgSend(param_3,"window");
  IVar7 = _objc_msgSend(IVar7,"screen");
  if (IVar7 == 0) {
    IVar7 = UIScreen::mainScreen((ID)&_OBJC_CLASS___UIScreen,"mainScreen");
  }
  IVar7 = UIScreen::isCaptured(IVar7,"isCaptured");
  DAT_0016c3da = (byte)IVar7;
  FUN_00054f38(0);
  FUN_0006cfb8();
  bVar1 = DAT_0016c351;
  bVar16 = bVar2;
  if ((bVar2 != DAT_0016c394) && (bVar16 = DAT_0016c394, DAT_00171960 != 0)) {
    IVar7 = _objc_msgSend(DAT_00171960,"applyCaptureProtection:",(ulong)DAT_0016c351);
    DAT_0016c3db = (undefined1)IVar7;
    DAT_0016c3dc = bVar1;
    bVar16 = DAT_0016c394;
    if ((int)IVar7 == 0) {
      DAT_0016c3dc = 0;
    }
  }
  if (((bVar16 | bVar2 ^ 0xff) & 1) == 0) {
    resetInput(param_1,"resetInput");
    bVar16 = DAT_0016c394;
  }
  if ((bVar3 & bVar16) == 0) {
    uVar18 = 1;
  }
  else {
    uVar18 = (uint)(DAT_0016c3da & DAT_0016c351) & (DAT_0016c3dc ^ 1);
  }
  IVar7 = menu_blur(param_1,"menu_blur");
  _objc_msgSend(IVar7,"setHidden:",(ulong)(uVar18 & 1));
  FUN_000117a4(0);
  if (*(char *)(lVar9 + 0x38e) == '\0') {
LAB_0006ccbc:
    IVar7 = _objc_msgSend(param_1,"isFirstResponder");
    if ((int)IVar7 != 0) {
      pcVar17 = FUN_0006d268;
      puVar15 = local_e0;
code_r0x0006ccec:
      *puVar15 = PTR___NSConcreteStackBlock_00168190;
      puVar15[1] = 0xc2000000;
      puVar15[2] = pcVar17;
      puVar15[3] = &DAT_00169518;
      puVar15[4] = param_1;
      _dispatch_async(PTR___dispatch_main_q_001681b0);
    }
  }
  else {
    IVar7 = _objc_msgSend(param_1,"isFirstResponder");
    if ((IVar7 & 1) == 0) {
      pcVar17 = FUN_0006d258;
      puVar15 = auStack_b8;
      goto code_r0x0006ccec;
    }
    if ((*(byte *)(lVar9 + 0x38e) & 1) == 0) goto LAB_0006ccbc;
  }
  bVar5 = release_pending(param_1,"release_pending");
  if (bVar5 != 0) {
    lVar9 = FUN_00007b54();
    *(undefined1 *)(lVar9 + 0x128) = 0;
    lVar9 = FUN_00007b54();
    *(undefined1 *)(lVar9 + 0x147) = 0;
    lVar9 = FUN_00007b54();
    *(undefined1 *)(lVar9 + 0x149) = 0;
    setRelease_pending_(param_1,"setRelease_pending:",0);
  }
  uVar14 = FUN_00007b64();
  FUN_0003c434(uVar14,IVar11,self);
  _objc_msgSend(self,"endEncoding");
  _objc_msgSend(IVar11,"presentDrawable:",IVar10);
  _objc_msgSend(IVar11,"commit");
  CATransaction::commit((ID)&_OBJC_CLASS___CATransaction,"commit");
LAB_0006cdc4:
  _objc_autoreleasePoolPop(uVar6);
  if (*(long *)PTR____stack_chk_guard_00168028 != local_90) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail(0);
  }
  return;
}

