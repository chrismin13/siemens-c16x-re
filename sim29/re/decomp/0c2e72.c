// FUN_0c2e72 @ 0c2e72  (662 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0c2e72(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  char cVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  
  uVar1 = DAT_00cdfa;
  if (_DAT_001ad4 < uVar1) {
    DAT_00ce24 = _DAT_001ad2;
    *(undefined1 *)(uint3)((short)&DAT_00e212 + (ushort)DAT_00f429) = 0;
  }
  uVar1 = DAT_00fd46;
  if ((uVar1 & 0x80) == 0) {
    uVar1 = DAT_00fd48;
    if (((uVar1 & 8) == 0) || (sVar2 = DAT_00ce24, sVar2 != 0)) {
      uVar1 = DAT_00fd48;
      if ((((uVar1 & 8) == 0) &&
          (*(short *)(uint3)((short)&DAT_00ce10 + (ushort)DAT_00f429 * 2) == 0)) &&
         (*(char *)(uint3)((short)&DAT_00e216 + (ushort)DAT_00f429) != '\0')) {
        uVar1 = DAT_00fd48;
        DAT_00fd48 = uVar1 | 0x20;
        uVar1 = DAT_00cdfa;
        if (uVar1 < _DAT_001ace) {
          uVar5 = *(undefined1 *)(uint3)((short)&DAT_00e212 + (ushort)DAT_00f429);
          DAT_00e21a = uVar5;
          uVar6 = FUN_098332(0x7210,uVar5);
          *(undefined2 *)(uint3)((short)&DAT_00ce10 + (ushort)DAT_00f429 * 2) = uVar6;
        }
        else {
          *(undefined2 *)(uint3)((short)&DAT_00ce10 + (ushort)DAT_00f429 * 2) = _DAT_001acc;
        }
        uVar5 = FUN_099064(*(undefined1 *)(uint3)((short)&DAT_00e216 + (ushort)DAT_00f429),
                           DAT_001aca);
        uVar1 = (short)&DAT_00e216 + (ushort)DAT_00f429;
        *(undefined1 *)(uint3)uVar1 = uVar5;
        if (*(char *)(uint3)uVar1 == '\0') {
          *(undefined1 *)(uint3)((short)&DAT_00e212 + (ushort)DAT_00f429) = 0;
        }
      }
    }
    else {
      uVar1 = (short)&DAT_00e212 + (ushort)DAT_00f429;
      if (*(byte *)(uint3)uVar1 < 4) {
        *(char *)(uint3)uVar1 = *(char *)(uint3)uVar1 + '\x01';
      }
      FUN_0c1e28();
      uVar5 = DAT_00e211;
      uVar5 = FUN_09853e(*(undefined1 *)(uint3)((short)&DAT_00e216 + (ushort)DAT_00f429),uVar5);
      uVar1 = (short)&DAT_00e216 + (ushort)DAT_00f429;
      *(undefined1 *)(uint3)uVar1 = uVar5;
      if (DAT_001a8b < *(byte *)(uint3)uVar1) {
        *(byte *)(uint3)uVar1 = DAT_001a8b;
      }
      uVar5 = *(undefined1 *)(uint3)((short)&DAT_00e212 + (ushort)DAT_00f429);
      DAT_00e21a = uVar5;
      uVar6 = FUN_098332(0x7210,uVar5);
      *(undefined2 *)(uint3)((short)&DAT_00ce10 + (ushort)DAT_00f429 * 2) = uVar6;
      uVar1 = DAT_00fd48;
      DAT_00fd48 = uVar1 | 0x20;
    }
  }
  uVar1 = DAT_00cdfa;
  if (_DAT_001af6 < uVar1) {
    DAT_00ce26 = _DAT_001af4;
  }
  uVar1 = DAT_00fd46;
  if ((uVar1 & 0x80) == 0) {
    uVar1 = DAT_00fd48;
    if ((((uVar1 & 8) == 0) || (uVar1 = DAT_00fd46, (uVar1 & 0x2000) == 0)) ||
       (sVar2 = DAT_00ce26, sVar2 != 0)) {
      if (((((*(short *)(uint3)((short)&DAT_00ce18 + (ushort)DAT_00f429 * 2) == 0) &&
            (uVar1 = DAT_00cdfa, uVar1 < _DAT_001aee)) &&
           (*(char *)(uint3)((short)&DAT_00e790 + (ushort)DAT_00f429) != '\0')) &&
          (((DAT_00227d != '\0' &&
            ((cVar4 = DAT_00e211, cVar4 == '\0' || (uVar1 = DAT_00fd48, (uVar1 & 8) == 0)))) ||
           ((DAT_00227d == '\0' && (uVar1 = DAT_00fd48, (uVar1 & 8) == 0)))))) &&
         (uVar1 = DAT_00fd46, (uVar1 & 0x2000) != 0)) {
        uVar1 = DAT_00fd48;
        DAT_00fd48 = uVar1 | 0x20;
        uVar5 = DAT_00e2c0;
        uVar6 = FUN_098332(0x7218,uVar5);
        *(undefined2 *)(uint3)((short)&DAT_00ce18 + (ushort)DAT_00f429 * 2) = uVar6;
        uVar5 = FUN_099064(*(undefined1 *)(uint3)((short)&DAT_00e790 + (ushort)DAT_00f429),
                           DAT_001aec);
        FUN_09aa26((short)&DAT_00e790 + (ushort)DAT_00f429,uVar5);
      }
    }
    else {
      uVar1 = (short)&DAT_00e790 + (ushort)DAT_00f429;
      if (*(byte *)(uint3)uVar1 < *(byte *)((short)&DAT_00e216 + (ushort)DAT_00f429)) {
        FUN_09aa26(uVar1,*(undefined1 *)(uint3)((short)&DAT_00e216 + (ushort)DAT_00f429));
      }
      else {
        bVar3 = DAT_00e211;
        uVar5 = FUN_09853e(*(undefined1 *)(uint3)((short)&DAT_00e790 + (ushort)DAT_00f429),
                           (ushort)bVar3 * (ushort)DAT_001aea >> 8);
        FUN_09aa26((short)&DAT_00e790 + (ushort)DAT_00f429,uVar5);
      }
      uVar1 = (short)&DAT_00e790 + (ushort)DAT_00f429;
      if (DAT_001a8c < *(byte *)(uint3)uVar1) {
        FUN_09aa26(uVar1,DAT_001a8c);
      }
      uVar5 = DAT_00e2c0;
      uVar6 = FUN_098332(0x7218,uVar5);
      *(undefined2 *)(uint3)((short)&DAT_00ce18 + (ushort)DAT_00f429 * 2) = uVar6;
      uVar1 = DAT_00fd48;
      DAT_00fd48 = uVar1 | 0x20;
    }
  }
  uVar1 = (short)&DAT_00e790 + (ushort)DAT_00f429;
  bVar3 = DAT_00e21c;
  if (bVar3 <= *(byte *)(uint3)uVar1) {
    DAT_00e21c = *(undefined1 *)(uint3)uVar1;
  }
  if (DAT_00f429 == 3) {
    uVar5 = DAT_00e21c;
    DAT_00e21b = uVar5;
    DAT_00e21c = 0;
  }
  return;
}


/* ---- disassembly ----
0c2e72  mov [-r0],r7
0c2e74  mov [-r0],r6
0c2e76  mov r4,0xcdfa
0c2e7a  cmp r4,0x1ad4
0c2e7e  jmpr cc_ULE,0x0c2e92
0c2e80  mov r5,0x1ad2
0c2e84  mov 0xce24,r5
0c2e88  movb RL4,#0x0
0c2e8a  movbz r2,0xf429
0c2e8e  movb [r2+#0xe212],RL4
0c2e92  LAB_0c2e92: jnb 0xfd46.0x7,0x0c2e9a
0c2e96  jmpa cc_UC,0x0c2f96
0c2e9a  LAB_0c2e9a: jnb 0xfd48.0x3,0x0c2f0e
0c2e9e  mov r4,0xce24
0c2ea2  cmp r4,#0x0
0c2ea4  jmpr cc_NE,0x0c2f0e
0c2ea6  mov r6,#0xe212
0c2eaa  movbz r5,0xf429
0c2eae  add r6,r5
0c2eb0  movb RL4,[r6]
0c2eb2  cmpb RL4,#0x4
0c2eb4  jmpr cc_NC,0x0c2ebc
0c2eb6  movb RL4,[r6]
0c2eb8  addb RL4,#0x1
0c2eba  movb [r6],RL4
0c2ebc  LAB_0c2ebc: calla cc_UC,0x0c1e28
0c2ec0  movbz r4,0xf429
0c2ec4  movb RL5,[r4+#0xe216]
0c2ec8  movbz r12,RL5
0c2eca  movbz r13,0xe211
0c2ece  calls 0x09853e
0c2ed2  mov r6,#0xe216
0c2ed6  movbz r5,0xf429
0c2eda  add r6,r5
0c2edc  movb [r6],RL4
0c2ede  movb RL4,[r6]
0c2ee0  cmpb RL4,0x1a8b
0c2ee4  jmpr cc_ULE,0x0c2eea
0c2ee6  movb [r6],0x1a8b
0c2eea  LAB_0c2eea: movbz r4,0xf429
0c2eee  movb RL5,[r4+#0xe212]
0c2ef2  movb 0xe21a,RL5
0c2ef6  mov r12,#0x7210
0c2efa  movbz r13,RL5
0c2efc  calls 0x098332
0c2f00  movbz r5,0xf429
0c2f04  shl r5,#0x1
0c2f06  mov [r5+#0xce10],r4
0c2f0a  bset 0xfd48.0x5
0c2f0c  jmpr cc_UC,0x0c2f96
0c2f0e  LAB_0c2f0e: jb 0xfd48.0x3,0x0c2f96
0c2f12  movbz r4,0xf429
0c2f16  shl r4,#0x1
0c2f18  mov r5,[r4+#0xce10]
0c2f1c  cmp r5,#0x0
0c2f1e  jmpr cc_NE,0x0c2f96
0c2f20  movbz r4,0xf429
0c2f24  movb RL5,[r4+#0xe216]
0c2f28  cmpb RL5,#0x0
0c2f2a  jmpr cc_EQ,0x0c2f96
0c2f2c  bset 0xfd48.0x5
0c2f2e  mov r4,0xcdfa
0c2f32  cmp r4,0x1ace
0c2f36  jmpr cc_NC,0x0c2f5a
0c2f38  movbz r5,0xf429
0c2f3c  movb RL4,[r5+#0xe212]
0c2f40  movb 0xe21a,RL4
0c2f44  mov r12,#0x7210
0c2f48  movbz r13,RL4
0c2f4a  calls 0x098332
0c2f4e  movbz r5,0xf429
0c2f52  shl r5,#0x1
0c2f54  mov [r5+#0xce10],r4
0c2f58  jmpr cc_UC,0x0c2f68
0c2f5a  LAB_0c2f5a: mov r4,0x1acc
0c2f5e  movbz r5,0xf429
0c2f62  shl r5,#0x1
0c2f64  mov [r5+#0xce10],r4
0c2f68  LAB_0c2f68: movbz r4,0xf429
0c2f6c  movb RL5,[r4+#0xe216]
0c2f70  movbz r12,RL5
0c2f72  movbz r13,0x1aca
0c2f76  calls 0x099064
0c2f7a  mov r6,#0xe216
0c2f7e  movbz r5,0xf429
0c2f82  add r6,r5
0c2f84  movb [r6],RL4
0c2f86  movb RL4,[r6]
0c2f88  cmpb RL4,#0x0
0c2f8a  jmpr cc_NE,0x0c2f96
0c2f8c  movb RL4,#0x0
0c2f8e  movbz r5,0xf429
0c2f92  movb [r5+#0xe212],RL4
0c2f96  LAB_0c2f96: mov r4,0xcdfa
0c2f9a  cmp r4,0x1af6
0c2f9e  jmpr cc_ULE,0x0c2fa8
0c2fa0  mov r5,0x1af4
0c2fa4  mov 0xce26,r5
0c2fa8  LAB_0c2fa8: jnb 0xfd46.0x7,0x0c2fb0
0c2fac  jmpa cc_UC,0x0c30d4
0c2fb0  LAB_0c2fb0: jnb 0xfd48.0x3,0x0c3052
0c2fb4  jnb 0xfd46.0xd,0x0c3052
0c2fb8  mov r4,0xce26
0c2fbc  cmp r4,#0x0
0c2fbe  jmpr cc_NE,0x0c3052
0c2fc0  mov r6,#0xe790
0c2fc4  movbz r5,0xf429
0c2fc8  add r6,r5
0c2fca  movb RL4,[r6]
0c2fcc  mov r2,#0xe216
0c2fd0  movbz r5,0xf429
0c2fd4  add r2,r5
0c2fd6  cmpb RL4,[r2]
0c2fd8  jmpr cc_NC,0x0c2fec
0c2fda  mov r12,r6
0c2fdc  movbz r4,0xf429
0c2fe0  movb RL5,[r4+#0xe216]
0c2fe4  movbz r13,RL5
0c2fe6  calls 0x09aa26
0c2fea  jmpr cc_UC,0x0c301c
0c2fec  LAB_0c2fec: movbz r4,0xf429
0c2ff0  movb RL5,[r4+#0xe790]
0c2ff4  movbz r12,RL5
0c2ff6  movbz r4,0xe211
0c2ffa  movbz r5,0x1aea
0c2ffe  mul r4,r5
0c3000  mov r4,0xfe0e
0c3004  shr r4,#0x8
0c3006  movbz r13,RL4
0c3008  calls 0x09853e
0c300c  movbz r13,RL4
0c300e  mov r12,#0xe790
0c3012  movbz r4,0xf429
0c3016  add r12,r4
0c3018  calls 0x09aa26
0c301c  LAB_0c301c: mov r6,#0xe790
0c3020  movbz r4,0xf429
0c3024  add r6,r4
0c3026  movb RL4,[r6]
0c3028  cmpb RL4,0x1a8c
0c302c  jmpr cc_ULE,0x0c3038
0c302e  mov r12,r6
0c3030  movbz r13,0x1a8c
0c3034  calls 0x09aa26
0c3038  LAB_0c3038: mov r12,#0x7218
0c303c  movbz r13,0xe2c0
0c3040  calls 0x098332
0c3044  movbz r5,0xf429
0c3048  shl r5,#0x1
0c304a  mov [r5+#0xce18],r4
0c304e  bset 0xfd48.0x5
0c3050  jmpr cc_UC,0x0c30d4
0c3052  LAB_0c3052: movbz r4,0xf429
0c3056  shl r4,#0x1
0c3058  mov r5,[r4+#0xce18]
0c305c  cmp r5,#0x0
0c305e  jmpr cc_NE,0x0c30d4
0c3060  mov r4,0xcdfa
0c3064  cmp r4,0x1aee
0c3068  jmpr cc_NC,0x0c30d4
0c306a  movbz r5,0xf429
0c306e  movb RL4,[r5+#0xe790]
0c3072  cmpb RL4,#0x0
0c3074  jmpr cc_EQ,0x0c30d4
0c3076  movb RL4,0x227d
0c307a  cmpb RL4,#0x0
0c307c  jmpr cc_EQ,0x0c308a
0c307e  movb RL5,0xe211
0c3082  cmpb RL5,#0x0
0c3084  jmpr cc_EQ,0x0c3096
0c3086  jnb 0xfd48.0x3,0x0c3096
0c308a  LAB_0c308a: movb RL4,0x227d
0c308e  cmpb RL4,#0x0
0c3090  jmpr cc_NE,0x0c30d4
0c3092  jb 0xfd48.0x3,0x0c30d4
0c3096  LAB_0c3096: jnb 0xfd46.0xd,0x0c30d4
0c309a  bset 0xfd48.0x5
0c309c  mov r12,#0x7218
0c30a0  movbz r13,0xe2c0
0c30a4  calls 0x098332
0c30a8  movbz r5,0xf429
0c30ac  shl r5,#0x1
0c30ae  mov [r5+#0xce18],r4
0c30b2  movbz r4,0xf429
0c30b6  movb RL5,[r4+#0xe790]
0c30ba  movbz r12,RL5
0c30bc  movbz r13,0x1aec
0c30c0  calls 0x099064
0c30c4  movbz r13,RL4
0c30c6  mov r12,#0xe790
0c30ca  movbz r4,0xf429
0c30ce  add r12,r4
0c30d0  calls 0x09aa26
0c30d4  LAB_0c30d4: mov r6,#0xe790
0c30d8  movbz r4,0xf429
0c30dc  add r6,r4
0c30de  movb RL4,[r6]
0c30e0  cmpb RL4,0xe21c
0c30e4  jmpr cc_NC,0x0c30ea
0c30e6  jmpr cc_UC,0x0c30e8
0c30e8  LAB_0c30e8: jmpr cc_UC,0x0c30ee
0c30ea  LAB_0c30ea: movb 0xe21c,[r6]
0c30ee  LAB_0c30ee: movb RL4,0xf429
0c30f2  cmpb RL4,#0x3
0c30f4  jmpr cc_NE,0x0c3102
0c30f6  movb RL5,0xe21c
0c30fa  movb 0xe21b,RL5
0c30fe  movb 0xe21c,0xff1c
0c3102  LAB_0c3102: mov r6,[r0+]
0c3104  mov r7,[r0+]
0c3106  ret
*/
