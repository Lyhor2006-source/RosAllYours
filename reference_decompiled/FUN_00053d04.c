
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00053d04(uint param_1)

{
  int iVar1;
  long lVar2;
  ulong uVar3;
  ulong uVar4;
  undefined4 uVar5;
  float fVar6;
  undefined8 local_40;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_00168028;
  FUN_0002bd80(0,0);
  FUN_0002bed0(0);
  DAT_0016c3e8 = 1;
  iVar1 = FUN_0003eefc(1);
  if ((((iVar1 != 0) && (iVar1 = FUN_00070314(), iVar1 != 0)) &&
      (lVar2 = FUN_0007011c(), lVar2 != 0)) && (lVar2 = FUN_00070754(), lVar2 != 0)) {
    FUN_000716a0();
    iVar1 = FUN_00073ff4();
    if (iVar1 != 0) {
      FUN_000716a0();
      uVar3 = FUN_0007c660();
      if ((uVar3 >> 0x20 != 0) && (uVar4 = FUN_0007011c(), uVar3 != uVar4)) {
        FUN_00055020("##aim_master","AIM CONTROL & TUNING",3,1);
        local_40 = 0;
        iVar1 = FUN_00027e28(0,"##aim_master_row",2,0x408000,&local_40);
        if (iVar1 != 0) {
          FUN_0002c114();
          FUN_0002dc18("Master Aimbot",0);
          FUN_00055248(0,"Enabled",&DAT_0016c208,0,0xffaaaeae);
          FUN_0002c114();
          FUN_000557ac("Trigger Mode","##trigger_mode",&DAT_0016c228,&PTR_s_Always_00168d08,4);
          FUN_0002a534();
        }
        FUN_0002f9cc();
        FUN_0002f684();
        local_40 = 0;
        iVar1 = FUN_00027e28(0,"##aim_tuning_grid",2,0x408000,&local_40);
        if (iVar1 != 0) {
          FUN_0002c114();
          FUN_000559dc(0x41a00000,0x43fa0000,"##fov","FOV Radius",&DAT_0016c218,"%.0f px");
          FUN_0002c114();
          iVar1 = FUN_000559dc(0x41200000,0x447a0000,"##adist","Aim Distance",&DAT_0016c21c,"%.0f m"
                              );
          if (iVar1 != 0) {
            DAT_0016c22c = DAT_0016c21c;
          }
          FUN_0002c114();
          FUN_000559dc(0x3f800000,0x41c80000,"##smooth","Smoothness",&DAT_0016c258,"%.1f");
          FUN_0002c114();
          FUN_000559dc(0x3f000000,0x40200000,"##power","Aim Power",&DAT_0016c230,"%.1fx");
          FUN_0002a534();
        }
        FUN_00055de4();
        if (1 < param_1) {
          DAT_0016c3e8 = 0;
          FUN_0002bed0(1);
          DAT_0016c3e8 = 1;
        }
        FUN_00055020("##aim_targeting","TARGETING",3,1);
        _DAT_0016c20c = 0;
        DAT_0016c210._4_4_ = 3;
        fVar6 = (float)FUN_00012330();
        fVar6 = fVar6 + -8.0;
        if (fVar6 <= 1.0) {
          fVar6 = 1.0;
        }
        uVar5 = 2;
        if (fVar6 < 240.0) {
          uVar5 = 1;
        }
        local_40 = 0;
        iVar1 = FUN_00027e28(0,"##aim_target_grid",uVar5,0x408000,&local_40);
        if (iVar1 != 0) {
          FUN_0002c114();
          local_40 = CONCAT71(local_40._1_7_,DAT_0016c220);
          iVar1 = FUN_00055248(0,"Silent Aim",&local_40,0,0xffaaaeae);
          if (iVar1 != 0) {
            DAT_0016c220 = (char)local_40;
            if ((char)local_40 != '\0') {
              DAT_0016c221 = 0;
              DAT_0016c235 = 1;
            }
          }
          FUN_0002c114();
          FUN_00055248(0,"Visible Check",&DAT_0016c222,0,0xffaaaeae);
          FUN_0002c114();
          FUN_00055248(0,"Ignore Knocked",&DAT_0016c223,0,0xffaaaeae);
          FUN_0002c114();
          FUN_00055248(0,"Show FOV Circle",&DAT_0016c235,0,0xffaaaeae);
          FUN_0002a534();
        }
        FUN_00055de4();
        goto LAB_00053da8;
      }
    }
  }
  FUN_0002dfc4("Aimbot requires an active aim permission.");
LAB_00053da8:
  DAT_0016c3e8 = 0;
  if (*(long *)PTR____stack_chk_guard_00168028 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}

