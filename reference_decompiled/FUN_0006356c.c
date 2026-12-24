
void FUN_0006356c(long *param_1,string *param_2,undefined8 *param_3,long param_4,undefined8 *param_5
                 )

{
  long *data;
  undefined8 *****data_00;
  byte bVar1;
  int iVar2;
  undefined8 uVar3;
  uchar *puVar4;
  ulong uVar5;
  ulong uVar6;
  uint uVar7;
  undefined8 *puVar8;
  long lVar9;
  long lVar10;
  long lVar11;
  long lVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined8 ****local_a8;
  ulong local_a0;
  undefined7 local_98;
  byte bStack_91;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_00168028;
  uVar7 = (uint)(char)*(byte *)((long)param_5 + 0x17);
  uVar5 = param_5[1];
  if (-1 < (int)uVar7) {
    uVar5 = (ulong)*(byte *)((long)param_5 + 0x17);
  }
  if (uVar5 != 0) {
    puVar8 = (undefined8 *)*param_5;
    if (-1 < (int)uVar7) {
      puVar8 = param_5;
    }
    do {
      *(undefined1 *)puVar8 = 0;
      uVar5 = uVar5 - 1;
      puVar8 = (undefined8 *)((long)puVar8 + 1);
    } while (uVar5 != 0);
    uVar7 = (uint)*(byte *)((long)param_5 + 0x17);
  }
  if ((uVar7 >> 7 & 1) == 0) {
    *(undefined1 *)param_5 = 0;
    *(undefined1 *)((long)param_5 + 0x17) = 0;
  }
  else {
    *(undefined1 *)*param_5 = 0;
    param_5[1] = 0;
  }
  bVar1 = *(byte *)((long)param_1 + 0x17);
  uVar5 = param_1[1];
  if (-1 < (char)bVar1) {
    uVar5 = (ulong)bVar1;
  }
  if ((0xffffffffffeffffe < uVar5 - 0x100069) && ((uVar5 - 0x58 & 0xf) == 0)) {
    data = (long *)*param_1;
    if (-1 < (char)bVar1) {
      data = param_1;
    }
    if (*data == 0x1505553414152) {
      std::string::string((string *)&local_a8,param_2);
      std::string::push_back((char)&local_a8);
      puVar8 = (undefined8 *)*param_3;
      if (-1 < *(char *)((long)param_3 + 0x17)) {
        puVar8 = param_3;
      }
      std::string::append((char *)&local_a8,(ulong)puVar8);
      uStack_68 = 0;
      local_70 = 0;
      uStack_58 = 0;
      uStack_60 = 0;
      uStack_88 = 0;
      local_90 = 0;
      uStack_78 = 0;
      uStack_80 = 0;
      if (-1 < (char)bStack_91) {
        local_a0 = (ulong)bStack_91;
      }
      if (local_a0 >> 0x20 == 0) {
        data_00 = (undefined8 *****)local_a8;
        if (-1 < (char)bStack_91) {
          data_00 = &local_a8;
        }
        puVar4 = _CC_SHA256(data_00,(CC_LONG)local_a0,(uchar *)&local_70);
        if (puVar4 == (uchar *)0x0) goto LAB_000637d8;
        lVar10 = data[4];
        lVar9 = data[3];
        lVar12 = data[2];
        lVar11 = data[1];
        uVar6 = CONCAT17((byte)((ulong)uStack_60 >> 0x38) ^ (byte)((ulong)lVar9 >> 0x38) |
                         (byte)((ulong)local_70 >> 0x38) ^ (byte)((ulong)lVar11 >> 0x38) |
                         (byte)((ulong)uStack_58 >> 0x38) ^ (byte)((ulong)lVar10 >> 0x38) |
                         (byte)((ulong)uStack_68 >> 0x38) ^ (byte)((ulong)lVar12 >> 0x38),
                         CONCAT16((byte)((ulong)uStack_60 >> 0x30) ^ (byte)((ulong)lVar9 >> 0x30) |
                                  (byte)((ulong)local_70 >> 0x30) ^ (byte)((ulong)lVar11 >> 0x30) |
                                  (byte)((ulong)uStack_58 >> 0x30) ^ (byte)((ulong)lVar10 >> 0x30) |
                                  (byte)((ulong)uStack_68 >> 0x30) ^ (byte)((ulong)lVar12 >> 0x30),
                                  CONCAT15((byte)((ulong)uStack_60 >> 0x28) ^
                                           (byte)((ulong)lVar9 >> 0x28) |
                                           (byte)((ulong)local_70 >> 0x28) ^
                                           (byte)((ulong)lVar11 >> 0x28) |
                                           (byte)((ulong)uStack_58 >> 0x28) ^
                                           (byte)((ulong)lVar10 >> 0x28) |
                                           (byte)((ulong)uStack_68 >> 0x28) ^
                                           (byte)((ulong)lVar12 >> 0x28),
                                           CONCAT14((byte)((ulong)uStack_60 >> 0x20) ^
                                                    (byte)((ulong)lVar9 >> 0x20) |
                                                    (byte)((ulong)local_70 >> 0x20) ^
                                                    (byte)((ulong)lVar11 >> 0x20) |
                                                    (byte)((ulong)uStack_58 >> 0x20) ^
                                                    (byte)((ulong)lVar10 >> 0x20) |
                                                    (byte)((ulong)uStack_68 >> 0x20) ^
                                                    (byte)((ulong)lVar12 >> 0x20),
                                                    CONCAT13((byte)((ulong)uStack_60 >> 0x18) ^
                                                             (byte)((ulong)lVar9 >> 0x18) |
                                                             (byte)((ulong)local_70 >> 0x18) ^
                                                             (byte)((ulong)lVar11 >> 0x18) |
                                                             (byte)((ulong)uStack_58 >> 0x18) ^
                                                             (byte)((ulong)lVar10 >> 0x18) |
                                                             (byte)((ulong)uStack_68 >> 0x18) ^
                                                             (byte)((ulong)lVar12 >> 0x18),
                                                             CONCAT12((byte)((ulong)uStack_60 >>
                                                                            0x10) ^
                                                                      (byte)((ulong)lVar9 >> 0x10) |
                                                                      (byte)((ulong)local_70 >> 0x10
                                                                            ) ^ (byte)((ulong)lVar11
                                                                                      >> 0x10) |
                                                                      (byte)((ulong)uStack_58 >>
                                                                            0x10) ^
                                                                      (byte)((ulong)lVar10 >> 0x10)
                                                                      | (byte)((ulong)uStack_68 >>
                                                                              0x10) ^
                                                                        (byte)((ulong)lVar12 >> 0x10
                                                                              ),
                                                                      CONCAT11((byte)((ulong)
                                                  uStack_60 >> 8) ^ (byte)((ulong)lVar9 >> 8) |
                                                  (byte)((ulong)local_70 >> 8) ^
                                                  (byte)((ulong)lVar11 >> 8) |
                                                  (byte)((ulong)uStack_58 >> 8) ^
                                                  (byte)((ulong)lVar10 >> 8) |
                                                  (byte)((ulong)uStack_68 >> 8) ^
                                                  (byte)((ulong)lVar12 >> 8),
                                                  (byte)uStack_60 ^ (byte)lVar9 |
                                                  (byte)local_70 ^ (byte)lVar11 |
                                                  (byte)uStack_58 ^ (byte)lVar10 |
                                                  (byte)uStack_68 ^ (byte)lVar12)))))));
        uVar6 = uVar6 | uVar6 >> 0x20;
        uVar7 = (uint)uVar6 | (uint)(uVar6 >> 0x10);
        if (((uVar7 | uVar7 >> 8) & 0xff) != 0) goto LAB_000637d8;
        _CCHmac(2,(void *)(param_4 + 0x20),0x20,data,uVar5 - 0x20,&local_90);
        uVar15 = *(undefined8 *)((long)data + (uVar5 - 0x18));
        uVar14 = *(undefined8 *)((long)data + (uVar5 - 0x20));
        uVar13 = *(undefined8 *)((long)data + (uVar5 - 8));
        uVar3 = *(undefined8 *)((long)data + (uVar5 - 0x10));
        uVar6 = CONCAT17((byte)((ulong)uStack_80 >> 0x38) ^ (byte)((ulong)uVar3 >> 0x38) |
                         (byte)((ulong)local_90 >> 0x38) ^ (byte)((ulong)uVar14 >> 0x38) |
                         (byte)((ulong)uStack_78 >> 0x38) ^ (byte)((ulong)uVar13 >> 0x38) |
                         (byte)((ulong)uStack_88 >> 0x38) ^ (byte)((ulong)uVar15 >> 0x38),
                         CONCAT16((byte)((ulong)uStack_80 >> 0x30) ^ (byte)((ulong)uVar3 >> 0x30) |
                                  (byte)((ulong)local_90 >> 0x30) ^ (byte)((ulong)uVar14 >> 0x30) |
                                  (byte)((ulong)uStack_78 >> 0x30) ^ (byte)((ulong)uVar13 >> 0x30) |
                                  (byte)((ulong)uStack_88 >> 0x30) ^ (byte)((ulong)uVar15 >> 0x30),
                                  CONCAT15((byte)((ulong)uStack_80 >> 0x28) ^
                                           (byte)((ulong)uVar3 >> 0x28) |
                                           (byte)((ulong)local_90 >> 0x28) ^
                                           (byte)((ulong)uVar14 >> 0x28) |
                                           (byte)((ulong)uStack_78 >> 0x28) ^
                                           (byte)((ulong)uVar13 >> 0x28) |
                                           (byte)((ulong)uStack_88 >> 0x28) ^
                                           (byte)((ulong)uVar15 >> 0x28),
                                           CONCAT14((byte)((ulong)uStack_80 >> 0x20) ^
                                                    (byte)((ulong)uVar3 >> 0x20) |
                                                    (byte)((ulong)local_90 >> 0x20) ^
                                                    (byte)((ulong)uVar14 >> 0x20) |
                                                    (byte)((ulong)uStack_78 >> 0x20) ^
                                                    (byte)((ulong)uVar13 >> 0x20) |
                                                    (byte)((ulong)uStack_88 >> 0x20) ^
                                                    (byte)((ulong)uVar15 >> 0x20),
                                                    CONCAT13((byte)((ulong)uStack_80 >> 0x18) ^
                                                             (byte)((ulong)uVar3 >> 0x18) |
                                                             (byte)((ulong)local_90 >> 0x18) ^
                                                             (byte)((ulong)uVar14 >> 0x18) |
                                                             (byte)((ulong)uStack_78 >> 0x18) ^
                                                             (byte)((ulong)uVar13 >> 0x18) |
                                                             (byte)((ulong)uStack_88 >> 0x18) ^
                                                             (byte)((ulong)uVar15 >> 0x18),
                                                             CONCAT12((byte)((ulong)uStack_80 >>
                                                                            0x10) ^
                                                                      (byte)((ulong)uVar3 >> 0x10) |
                                                                      (byte)((ulong)local_90 >> 0x10
                                                                            ) ^ (byte)((ulong)uVar14
                                                                                      >> 0x10) |
                                                                      (byte)((ulong)uStack_78 >>
                                                                            0x10) ^
                                                                      (byte)((ulong)uVar13 >> 0x10)
                                                                      | (byte)((ulong)uStack_88 >>
                                                                              0x10) ^
                                                                        (byte)((ulong)uVar15 >> 0x10
                                                                              ),
                                                                      CONCAT11((byte)((ulong)
                                                  uStack_80 >> 8) ^ (byte)((ulong)uVar3 >> 8) |
                                                  (byte)((ulong)local_90 >> 8) ^
                                                  (byte)((ulong)uVar14 >> 8) |
                                                  (byte)((ulong)uStack_78 >> 8) ^
                                                  (byte)((ulong)uVar13 >> 8) |
                                                  (byte)((ulong)uStack_88 >> 8) ^
                                                  (byte)((ulong)uVar15 >> 8),
                                                  (byte)uStack_80 ^ (byte)uVar3 |
                                                  (byte)local_90 ^ (byte)uVar14 |
                                                  (byte)uStack_78 ^ (byte)uVar13 |
                                                  (byte)uStack_88 ^ (byte)uVar15)))))));
        uVar6 = uVar6 | uVar6 >> 0x20;
        uVar7 = (uint)uVar6 | (uint)(uVar6 >> 0x10);
        if (((uVar7 | uVar7 >> 8) & 0xff) != 0) goto LAB_000637d8;
        iVar2 = FUN_00063940(param_4,data + 5,data + 7,uVar5 - 0x58,param_5);
        if (iVar2 == 0) {
LAB_000637cc:
          FUN_00063304(param_5);
          goto LAB_000637d8;
        }
        uVar5 = param_5[1];
        if ((*(byte *)((long)param_5 + 0x17) & 0x80) == 0) {
          uVar5 = (ulong)*(byte *)((long)param_5 + 0x17);
        }
        if (uVar5 - 0x100001 < 0xfffffffffff00000) goto LAB_000637cc;
        uVar3 = 1;
      }
      else {
LAB_000637d8:
        uVar3 = 0;
      }
      if ((char)bStack_91 < '\0') {
        operator_delete(local_a8,CONCAT17(bStack_91,local_98) & 0x7fffffffffffffff);
      }
      goto LAB_0006364c;
    }
  }
  uVar3 = 0;
LAB_0006364c:
  if (*(long *)PTR____stack_chk_guard_00168028 != local_48) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail(uVar3);
  }
  return;
}

