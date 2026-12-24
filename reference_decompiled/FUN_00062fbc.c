
void FUN_00062fbc(undefined8 param_1,char *param_2,undefined8 *param_3)

{
  size_t sVar1;
  undefined8 ****ppppuVar2;
  undefined8 uVar3;
  ulong uVar4;
  long lVar5;
  uint uVar6;
  undefined8 *puVar7;
  undefined8 ***local_c8;
  size_t local_c0;
  undefined8 local_b8;
  void *local_b0;
  undefined6 uStack_a8;
  undefined2 uStack_a2;
  undefined6 uStack_a0;
  undefined1 uStack_9a;
  char cStack_99;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 local_60;
  undefined8 local_58;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_00168028;
  uVar6 = (uint)(char)*(byte *)((long)param_3 + 0x17);
  uVar4 = param_3[1];
  if (-1 < (int)uVar6) {
    uVar4 = (ulong)*(byte *)((long)param_3 + 0x17);
  }
  if (uVar4 != 0) {
    puVar7 = (undefined8 *)*param_3;
    if (-1 < (int)uVar6) {
      puVar7 = param_3;
    }
    do {
      *(undefined1 *)puVar7 = 0;
      uVar4 = uVar4 - 1;
      puVar7 = (undefined8 *)((long)puVar7 + 1);
    } while (uVar4 != 0);
    uVar6 = (uint)*(byte *)((long)param_3 + 0x17);
  }
  if ((uVar6 >> 7 & 1) == 0) {
    *(undefined1 *)param_3 = 0;
    *(undefined1 *)((long)param_3 + 0x17) = 0;
  }
  else {
    *(undefined1 *)*param_3 = 0;
    param_3[1] = 0;
  }
  lVar5 = 0;
  uStack_68 = 0;
  local_70 = 0;
  local_58 = 0;
  local_60 = 0;
  uStack_88 = 0;
  local_90 = 0;
  local_78 = 0;
  local_80 = 0;
  do {
    *(undefined1 *)((long)&local_90 + lVar5) = (&DAT_000bb090)[lVar5] ^ (&DAT_000bb050)[lVar5];
    lVar5 = lVar5 + 1;
  } while (lVar5 != 0x40);
  uStack_a8 = 0x333333363154;
  local_b0 = (void *)0x3331323136323032;
  uStack_a2 = 0x3637;
  uStack_a0 = 0x5a3932343536;
  uStack_9a = 0;
  cStack_99 = '\x16';
  sVar1 = _strlen(param_2);
  if (0x7fffffffffffffef < sVar1) {
                    /* WARNING: Subroutine does not return */
    FUN_0004dc80(&local_c8);
  }
  if (sVar1 < 0x17) {
    local_b8 = CONCAT17((char)sVar1,(undefined7)local_b8);
    ppppuVar2 = &local_c8;
    if (sVar1 == 0) goto LAB_00063108;
  }
  else {
    uVar4 = (sVar1 | 0xf) + 1;
    ppppuVar2 = operator_new(uVar4);
    local_b8 = uVar4 | 0x8000000000000000;
    local_c8 = ppppuVar2;
    local_c0 = sVar1;
  }
  _memcpy(ppppuVar2,param_2,sVar1);
LAB_00063108:
  *(undefined1 *)((long)ppppuVar2 + sVar1) = 0;
  uVar3 = FUN_0006356c(param_1,&local_b0,&local_c8,&local_90,param_3);
  if ((long)local_b8 < 0) {
    operator_delete(local_c8,local_b8 & 0x7fffffffffffffff);
  }
  if (cStack_99 < '\0') {
    operator_delete(local_b0,CONCAT17(cStack_99,CONCAT16(uStack_9a,uStack_a0)) & 0x7fffffffffffffff)
    ;
  }
  local_90 = 0;
  uStack_88 = 0;
  local_80 = 0;
  local_78 = 0;
  local_70 = 0;
  uStack_68 = 0;
  local_60 = 0;
  local_58 = 0;
  if (*(long *)PTR____stack_chk_guard_00168028 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail(uVar3);
}

