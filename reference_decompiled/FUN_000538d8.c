
void FUN_000538d8(void)

{
  int iVar1;
  long lVar2;
  ulong uVar3;
  ulong uVar4;
  char *local_70;
  char *pcStack_68;
  char *local_60;
  char *pcStack_58;
  char *local_50;
  char *pcStack_48;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_00168028;
  iVar1 = FUN_0003eefc(0);
  if ((((iVar1 != 0) && (iVar1 = FUN_00070314(), iVar1 != 0)) &&
      (lVar2 = FUN_0007011c(), lVar2 != 0)) && (lVar2 = FUN_00070754(), lVar2 != 0)) {
    FUN_000716a0();
    iVar1 = FUN_00073ff4();
    if (iVar1 != 0) {
      FUN_000716a0();
      uVar3 = FUN_0007c660();
      if ((uVar3 >> 0x20 != 0) && (uVar4 = FUN_0007011c(), uVar3 != uVar4)) {
        FUN_00055020("##esp_master","PLAYER ESP",0,1);
        FUN_00055248(0,"Master ESP",&DAT_0016c348,0,0xffaaaeae);
        FUN_0002f9cc();
        local_70 = (char *)0x0;
        uVar3 = FUN_00027e28(0,"##esp_controls",2,0x408000,&local_70);
        if ((uVar3 & 1) != 0) {
          FUN_0002bd80(0,0);
          FUN_0002bed0(0);
          FUN_00055248(0,"ESP Lines",0x16c350,0,0xffaaaeae);
          FUN_0002bed0(1);
          FUN_00055248(0,"Show Box",&DAT_0016c349,0,0xffaaaeae);
          FUN_0002bd80(0,0);
          FUN_0002bed0(0);
          FUN_00055248(0,"Health Bar",&DAT_0016c34a,0,0xffaaaeae);
          FUN_0002bed0(1);
          FUN_00055248(0,"Player Name",&DAT_0016c34b,0,0xffaaaeae);
          FUN_0002bd80(0,0);
          FUN_0002bed0(0);
          FUN_00055248(0,"Distance",&DAT_0016c34c,0,0xffaaaeae);
          FUN_0002bed0(1);
          FUN_00055248(0,"Edge Arrows",0x16c34d,0,0xffaaaeae);
          FUN_0002bd80(0,0);
          FUN_0002bed0(0);
          FUN_00055248(0,"Enemy Count",&DAT_0016c34e,0,0xffaaaeae);
          FUN_0002bed0(1);
          FUN_00055248(0,"X-Ray",&DAT_0016c367,0,0xffaaaeae);
          if (((DAT_0016c367 & 1) != 0) && (iVar1 = FUN_00007250(0), iVar1 != 0)) {
            FUN_00057c48(&local_70);
            FUN_000115d0("%s");
            if ((long)local_60 < 0) {
              operator_delete(local_70,(ulong)local_60 & 0x7fffffffffffffff);
            }
          }
          FUN_0002bd80(0,0);
          FUN_0002bed0(0);
          pcStack_48 = "Corner Box";
          local_50 = "2D Box";
          FUN_000557ac("Box Style","##box_style",&DAT_0016c35c,&local_50,2);
          FUN_0002bed0(1);
          pcStack_68 = "Line: Crosshair";
          local_70 = "Line: Top";
          pcStack_58 = "Line: Floating Bar";
          local_60 = "Line: Bottom";
          FUN_00013998((DAT_0016c34f._1_1_ ^ 0xff) & 1);
          FUN_000557ac("Line Origin","##line_pos",&DAT_0016c354,&local_70,4);
          FUN_00013ad4();
          FUN_0002a534();
        }
        if ((DAT_0016c34f._1_1_ != 0) && (DAT_0016c354 == 3)) {
          FUN_000559dc(0x41a00000,0x43fa0000,"##line_height","Line height",&DAT_0016c358,"%.0f px");
        }
        FUN_00055de4();
        if (*(long *)PTR____stack_chk_guard_00168028 == local_38) {
          return;
        }
        goto LAB_00053cdc;
      }
    }
  }
  if (*(long *)PTR____stack_chk_guard_00168028 == local_38) {
    FUN_0002dc18("Visuals unauthorized",0);
    return;
  }
LAB_00053cdc:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

