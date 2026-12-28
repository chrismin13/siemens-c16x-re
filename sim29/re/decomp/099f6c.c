// FUN_099f6c @ 099f6c  (794 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_099f6c(void)

{
  ushort uVar1;
  byte bVar2;
  char cVar3;
  short sVar4;
  
  uVar1 = DAT_00c088;
  if ((uVar1 & 0x1000) == 0) {
    uVar1 = DAT_00c088;
    if ((uVar1 & 0x800) != 0) {
      bVar2 = DAT_00c045;
      sVar4 = DAT_00c080;
      uVar1 = *(short *)(uint3)((ushort)bVar2 * 8 + 0x3e74 & 0x3fff) - sVar4;
      if (uVar1 < 0x65) {
        FUN_09a286((short)&DAT_00c080,(short)&DAT_00c08c,uVar1 + 1);
        cVar3 = DAT_00c045;
        DAT_00c045 = cVar3 + '\x01';
        bVar2 = DAT_00c045;
        if (bVar2 < DAT_003e6e) {
          DAT_00c080 = *(undefined2 *)(uint3)((short)&DAT_003e70 + (ushort)bVar2 * 8 & 0x3fff);
          DAT_00c082 = *(undefined2 *)(uint3)((short)&DAT_003e72 + (ushort)bVar2 * 8 & 0x3fff);
        }
        else {
          sVar4 = DAT_00c08c;
          if (sVar4 == _DAT_003e6c) {
            uVar1 = DAT_00c088;
            DAT_00c088 = uVar1 & 0xf7ff;
            uVar1 = DAT_00c088;
            DAT_00c088 = uVar1 | 0x2400;
          }
          else {
            uVar1 = DAT_00c088;
            DAT_00c088 = uVar1 & 0xf3ff;
            uVar1 = DAT_00c088;
            DAT_00c088 = uVar1 | 0x2000;
          }
        }
      }
      else {
        FUN_09a286((short)&DAT_00c080,(short)&DAT_00c08c,100);
      }
    }
  }
  else {
    uVar1 = DAT_00c088;
    DAT_00c088 = uVar1 & 0x83ff;
    if (_DAT_003e72 + 1U == (ushort)(_DAT_003e70 != -1) && _DAT_003e70 == -1) {
      uVar1 = DAT_00c088;
      DAT_00c088 = uVar1 | 0x6000;
    }
    else {
      DAT_00c080 = _DAT_003e70;
      DAT_00c082 = _DAT_003e72;
      DAT_00c08c = _DAT_003fe6;
      uVar1 = DAT_00c088;
      DAT_00c088 = uVar1 | 0x800;
    }
    DAT_00c045 = 0;
  }
  uVar1 = DAT_00c088;
  if ((uVar1 & 0x80) == 0) {
    uVar1 = DAT_00c088;
    if ((uVar1 & 0x40) != 0) {
      bVar2 = DAT_00c043;
      sVar4 = DAT_00c07c;
      uVar1 = *(short *)(uint3)((ushort)bVar2 * 8 + 0x4018) - sVar4;
      if (uVar1 < 0x29) {
        FUN_09a286((short)&DAT_00c07c,(short)&DAT_00c08a,uVar1 + 1);
        cVar3 = DAT_00c043;
        DAT_00c043 = cVar3 + '\x01';
        bVar2 = DAT_00c043;
        if (bVar2 < DAT_004012) {
          DAT_00c07c = *(undefined2 *)(uint3)((short)&DAT_004014 + (ushort)bVar2 * 8);
          DAT_00c07e = *(undefined2 *)(uint3)((short)&DAT_004016 + (ushort)bVar2 * 8);
        }
        else {
          sVar4 = DAT_00c08a;
          if (sVar4 == _DAT_004010) {
            uVar1 = DAT_00c088;
            DAT_00c088 = uVar1 & 0xffbf;
            uVar1 = DAT_00c088;
            DAT_00c088 = uVar1 | 0x120;
          }
          else {
            uVar1 = DAT_00c088;
            DAT_00c088 = uVar1 & 0xff9f;
            uVar1 = DAT_00c088;
            DAT_00c088 = uVar1 | 0x100;
          }
        }
      }
      else {
        FUN_09a286((short)&DAT_00c07c,(short)&DAT_00c08a,0x28);
      }
    }
  }
  else {
    uVar1 = DAT_00c088;
    DAT_00c088 = uVar1 & 0xfc1f;
    if (_DAT_004016 + 1U == (ushort)(_DAT_004014 != -1) && _DAT_004014 == -1) {
      uVar1 = DAT_00c088;
      DAT_00c088 = uVar1 | 0x300;
    }
    else {
      DAT_00c07c = _DAT_004014;
      DAT_00c07e = _DAT_004016;
      DAT_00c08a._0_1_ = *(undefined1 *)((uint3)_DAT_004224 + (uint3)_DAT_004226 * 0x10000);
      DAT_00c08a._1_1_ =
           *(undefined1 *)
            ((uint3)(_DAT_004224 + 1) + (uint3)(_DAT_004226 + (0xfffe < _DAT_004224)) * 0x10000);
      uVar1 = DAT_00c088;
      DAT_00c088 = uVar1 | 0x40;
    }
    DAT_00c043 = 0;
  }
  uVar1 = DAT_00c088;
  if ((uVar1 & 4) == 0) {
    uVar1 = DAT_00c088;
    if ((uVar1 & 2) != 0) {
      bVar2 = DAT_00c044;
      sVar4 = DAT_00c084;
      uVar1 = *(short *)(uint3)((ushort)bVar2 * 8 + 0xb7f8) - sVar4;
      if (uVar1 < 0xb) {
        FUN_09a286((short)&DAT_00c084,(short)&DAT_00c08e,uVar1 + 1);
        cVar3 = DAT_00c044;
        DAT_00c044 = cVar3 + '\x01';
        bVar2 = DAT_00c044;
        if (bVar2 < DAT_00b7f2) {
          DAT_00c084 = *(undefined2 *)(uint3)((short)&DAT_00b7f4 + (ushort)bVar2 * 8);
          DAT_00c086 = *(undefined2 *)(uint3)((short)&DAT_00b7f6 + (ushort)bVar2 * 8);
        }
        else {
          sVar4 = DAT_00c08e;
          if (sVar4 == _DAT_00b7f0) {
            uVar1 = DAT_00c088;
            DAT_00c088 = uVar1 & 0xfffd;
            uVar1 = DAT_00c088;
            DAT_00c088 = uVar1 | 9;
          }
          else {
            uVar1 = DAT_00c088;
            DAT_00c088 = uVar1 & 0xfffc;
            uVar1 = DAT_00c088;
            DAT_00c088 = uVar1 | 8;
          }
        }
      }
      else {
        FUN_09a286((short)&DAT_00c084,(short)&DAT_00c08e,10);
      }
    }
  }
  else {
    uVar1 = DAT_00c088;
    DAT_00c088 = uVar1 & 0xffe0;
    if (_DAT_00b7f6 + 1U == (ushort)(_DAT_00b7f4 != -1) && _DAT_00b7f4 == -1) {
      uVar1 = DAT_00c088;
      DAT_00c088 = uVar1 | 0x18;
    }
    else {
      DAT_00c084 = _DAT_00b7f4;
      DAT_00c086 = _DAT_00b7f6;
      DAT_00c08e = *(undefined2 *)((uint3)_DAT_004244 + (uint3)_DAT_004246 * 0x10000);
      uVar1 = DAT_00c088;
      DAT_00c088 = uVar1 | 2;
    }
    DAT_00c044 = 0;
  }
  return;
}


/* ---- disassembly ----
099f6c  mov [-r0],r9
099f6e  mov r4,0xc088
099f72  and r4,#0x1000
099f76  cmp r4,#0x0
099f78  jmpr cc_EQ,0x099fd8
099f7a  mov r4,#0x83ff
099f7e  and 0xc088,r4
099f82  extp 0x0, #0x1
099f86  mov r4,0x3e70
099f8a  extp 0x0, #0x1
099f8e  mov r5,0x3e72
099f92  sub r4,#0xffff
099f96  subc r5,#0xffff
099f9a  jmpr cc_EQ,0x099fca
099f9c  extp 0x0, #0x1
099fa0  mov r4,0x3e70
099fa4  extp 0x0, #0x1
099fa8  mov r5,0x3e72
099fac  mov 0xc080,r4
099fb0  mov 0xc082,r5
099fb4  extp 0x0, #0x1
099fb8  mov r2,0x3fe6
099fbc  mov 0xc08c,r2
099fc0  mov r3,#0x800
099fc4  or 0xc088,r3
099fc8  jmpr cc_UC,0x099fd2
099fca  LAB_099fca: mov r4,#0x6000
099fce  or 0xc088,r4
099fd2  LAB_099fd2: movb 0xc045,0xff1c
099fd6  jmpr cc_UC,0x09a08a
099fd8  LAB_099fd8: mov r4,0xc088
099fdc  and r4,#0x800
099fe0  cmp r4,#0x0
099fe2  jmpr cc_EQ,0x09a08a
099fe4  movbz r4,0xc045
099fe8  shl r4,#0x3
099fea  extp 0x0, #0x3
099fee  mov r10,[r4+#0x3e74]
099ff2  mov r11,[r4+#0x3e76]
099ff6  nop
099ff8  sub r10,0xc080
099ffc  subc r11,0xc082
09a000  mov r9,r10
09a002  cmp r9,#0x64
09a006  jmpr cc_ULE,0x09a01a
09a008  mov r12,#0xc080
09a00c  mov r13,#0xc08c
09a010  mov r14,#0x64
09a014  calla cc_UC,0x09a286
09a018  jmpr cc_UC,0x09a08a
09a01a  LAB_09a01a: mov r12,#0xc080
09a01e  mov r13,#0xc08c
09a022  mov r14,#0x1
09a024  add r14,r9
09a026  calla cc_UC,0x09a286
09a02a  subb 0xc045,0xff1e
09a02e  movb RL4,0xc045
09a032  extp 0x0, #0x1
09a036  movb RL5,0x3e6e
09a03a  cmpb RL4,RL5
09a03c  jmpr cc_NC,0x09a05a
09a03e  movbz r4,RL4
09a040  shl r4,#0x3
09a042  extp 0x0, #0x3
09a046  mov r10,[r4+#0x3e70]
09a04a  mov r11,[r4+#0x3e72]
09a04e  nop
09a050  mov 0xc080,r10
09a054  mov 0xc082,r11
09a058  jmpr cc_UC,0x09a08a
09a05a  LAB_09a05a: mov r4,0xc08c
09a05e  extp 0x0, #0x1
09a062  cmp r4,0x3e6c
09a066  jmpr cc_NE,0x09a07a
09a068  mov r5,#0xf7ff
09a06c  and 0xc088,r5
09a070  mov r2,#0x2400
09a074  or 0xc088,r2
09a078  jmpr cc_UC,0x09a08a
09a07a  LAB_09a07a: mov r4,#0xf3ff
09a07e  and 0xc088,r4
09a082  mov r4,#0x2000
09a086  or 0xc088,r4
09a08a  LAB_09a08a: mov r4,0xc088
09a08e  and r4,#0x80
09a092  cmp r4,#0x0
09a094  jmpr cc_EQ,0x09a0f4
09a096  mov r4,#0xfc1f
09a09a  and 0xc088,r4
09a09e  mov r4,0x4014
09a0a2  mov r5,0x4016
09a0a6  sub r4,#0xffff
09a0aa  subc r5,#0xffff
09a0ae  jmpr cc_EQ,0x09a0e6
09a0b0  mov r4,0x4014
09a0b4  mov r5,0x4016
09a0b8  mov 0xc07c,r4
09a0bc  mov 0xc07e,r5
09a0c0  mov r4,0x4224
09a0c4  mov r5,0x4226
09a0c8  exts r5, #0x1
09a0ca  movb RL3,[r4]
09a0cc  movb 0xc08a,RL3
09a0d0  add r4,#0x1
09a0d2  addc r5,#0x0
09a0d4  exts r5, #0x1
09a0d6  movb RL2,[r4]
09a0d8  movb 0xc08b,RL2
09a0dc  mov r4,#0x40
09a0e0  or 0xc088,r4
09a0e4  jmpr cc_UC,0x09a0ee
09a0e6  LAB_09a0e6: mov r4,#0x300
09a0ea  or 0xc088,r4
09a0ee  LAB_09a0ee: movb 0xc043,0xff1c
09a0f2  jmpr cc_UC,0x09a192
09a0f4  LAB_09a0f4: mov r4,0xc088
09a0f8  and r4,#0x40
09a0fc  cmp r4,#0x0
09a0fe  jmpr cc_EQ,0x09a192
09a100  movbz r4,0xc043
09a104  shl r4,#0x3
09a106  mov r10,[r4+#0x4018]
09a10a  mov r11,[r4+#0x401a]
09a10e  sub r10,0xc07c
09a112  subc r11,0xc07e
09a116  mov r9,r10
09a118  cmp r9,#0x28
09a11c  jmpr cc_ULE,0x09a130
09a11e  mov r12,#0xc07c
09a122  mov r13,#0xc08a
09a126  mov r14,#0x28
09a12a  calla cc_UC,0x09a286
09a12e  jmpr cc_UC,0x09a192
09a130  LAB_09a130: mov r12,#0xc07c
09a134  mov r13,#0xc08a
09a138  mov r14,#0x1
09a13a  add r14,r9
09a13c  calla cc_UC,0x09a286
09a140  subb 0xc043,0xff1e
09a144  movb RL4,0xc043
09a148  movb RL5,0x4012
09a14c  cmpb RL4,RL5
09a14e  jmpr cc_NC,0x09a166
09a150  movbz r4,RL4
09a152  shl r4,#0x3
09a154  mov r10,[r4+#0x4014]
09a158  mov r11,[r4+#0x4016]
09a15c  mov 0xc07c,r10
09a160  mov 0xc07e,r11
09a164  jmpr cc_UC,0x09a192
09a166  LAB_09a166: mov r4,0xc08a
09a16a  cmp r4,0x4010
09a16e  jmpr cc_NE,0x09a182
09a170  mov r5,#0xffbf
09a174  and 0xc088,r5
09a178  mov r2,#0x120
09a17c  or 0xc088,r2
09a180  jmpr cc_UC,0x09a192
09a182  LAB_09a182: mov r4,#0xff9f
09a186  and 0xc088,r4
09a18a  mov r4,#0x100
09a18e  or 0xc088,r4
09a192  LAB_09a192: mov r4,0xc088
09a196  and r4,#0x4
09a198  cmp r4,#0x0
09a19a  jmpr cc_EQ,0x09a1ec
09a19c  mov r4,#0xffe0
09a1a0  and 0xc088,r4
09a1a4  mov r4,0xb7f4
09a1a8  mov r5,0xb7f6
09a1ac  sub r4,#0xffff
09a1b0  subc r5,#0xffff
09a1b4  jmpr cc_EQ,0x09a1de
09a1b6  mov r4,0xb7f4
09a1ba  mov r5,0xb7f6
09a1be  mov 0xc084,r4
09a1c2  mov 0xc086,r5
09a1c6  mov r4,0x4244
09a1ca  mov r5,0x4246
09a1ce  exts r5, #0x1
09a1d0  mov r2,[r4]
09a1d2  mov 0xc08e,r2
09a1d6  mov r3,#0x2
09a1d8  or 0xc088,r3
09a1dc  jmpr cc_UC,0x09a1e6
09a1de  LAB_09a1de: mov r4,#0x18
09a1e2  or 0xc088,r4
09a1e6  LAB_09a1e6: movb 0xc044,0xff1c
09a1ea  jmpr cc_UC,0x09a282
09a1ec  LAB_09a1ec: mov r4,0xc088
09a1f0  and r4,#0x2
09a1f2  cmp r4,#0x0
09a1f4  jmpr cc_EQ,0x09a282
09a1f6  movbz r4,0xc044
09a1fa  shl r4,#0x3
09a1fc  mov r10,[r4+#0xb7f8]
09a200  mov r11,[r4+#0xb7fa]
09a204  sub r10,0xc084
09a208  subc r11,0xc086
09a20c  mov r9,r10
09a20e  cmp r9,#0xa
09a212  jmpr cc_ULE,0x09a224
09a214  mov r12,#0xc084
09a218  mov r13,#0xc08e
09a21c  mov r14,#0xa
09a21e  calla cc_UC,0x09a286
09a222  jmpr cc_UC,0x09a282
09a224  LAB_09a224: mov r12,#0xc084
09a228  mov r13,#0xc08e
09a22c  mov r14,#0x1
09a22e  add r14,r9
09a230  calla cc_UC,0x09a286
09a234  subb 0xc044,0xff1e
09a238  movb RL4,0xc044
09a23c  movb RL5,0xb7f2
09a240  cmpb RL4,RL5
09a242  jmpr cc_NC,0x09a25a
09a244  movbz r4,RL4
09a246  shl r4,#0x3
09a248  mov r10,[r4+#0xb7f4]
09a24c  mov r11,[r4+#0xb7f6]
09a250  mov 0xc084,r10
09a254  mov 0xc086,r11
09a258  jmpr cc_UC,0x09a282
09a25a  LAB_09a25a: mov r4,0xc08e
09a25e  cmp r4,0xb7f0
09a262  jmpr cc_NE,0x09a274
09a264  mov r5,#0xfffd
09a268  and 0xc088,r5
09a26c  mov r2,#0x9
09a26e  or 0xc088,r2
09a272  jmpr cc_UC,0x09a282
09a274  LAB_09a274: mov r4,#0xfffc
09a278  and 0xc088,r4
09a27c  mov r4,#0x8
09a27e  or 0xc088,r4
09a282  LAB_09a282: mov r9,[r0+]
09a284  rets
*/
