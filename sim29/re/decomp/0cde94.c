// FUN_0cde94 @ 0cde94  (176 bytes)

void FUN_0cde94(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  sVar2 = DAT_00d008;
  uVar1 = DAT_00fd36;
  if ((uVar1 & 1) != 0) {
    uVar1 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar1 = PSW;
    if ((uVar1 & 0x40) == 0) {
      *(undefined2 *)(uint3)(sVar2 + 0x170) = 0;
    }
    else {
      uVar1 = DAT_00fdb2;
      if (((uVar1 & 0x200) != 0) && (uVar1 = DAT_00fdb6, (uVar1 & 0x40) == 0)) {
        *(ushort *)(uint3)(sVar2 + 0x170) =
             (ushort)*(byte *)(uint3)(sVar2 + 0x86) + (ushort)*(byte *)(uint3)(sVar2 + 0x88);
      }
    }
    uVar1 = DAT_00fd4a;
    if (((uVar1 & 8) == 0) && (uVar1 = DAT_00fd5c, (uVar1 & 0x100) != 0)) {
      uVar1 = sVar2 + 0x152;
      if (*(ushort *)(uint3)uVar1 < 5) {
                    /* WARNING: Could not emulate address calculation at 0x0cdf04 */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)((uint3)*(ushort *)(*(ushort *)(uint3)uVar1 * 2 + 0x767e & 0x3fff) | 0xc0000))();
        return;
      }
      *(undefined2 *)(uint3)uVar1 = 4;
      if (*(ushort *)(uint3)uVar1 < 5) {
                    /* WARNING: Could not emulate address calculation at 0x0ce1fa */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)((uint3)*(ushort *)(*(ushort *)(uint3)uVar1 * 2 + 0x7688 & 0x3fff) | 0xc0000))();
        return;
      }
      *(undefined2 *)(uint3)(sVar2 + 0x152) = 4;
      uVar1 = DAT_00fd4a;
      if ((uVar1 & 8) == 0) {
        FUN_0ae4fc(0x71,0,1);
        uVar4 = DAT_00fdb4;
        uVar3 = PSW;
        uVar1 = DAT_00fdb4;
        DAT_00fdb4 = uVar1 & 0xffef | ((uVar3 & 0x40) >> 6) << 4;
      }
    }
    uVar1 = DAT_00fd5c;
    uVar3 = DAT_00fd5c;
    DAT_00fd5c = uVar3 & 0xfeff | ((uVar1 & 0x100) >> 8 ^ 1) << 8;
  }
  return;
}


/* ---- disassembly ----
0cde94  mov [-r0],r9
0cde96  mov [-r0],r8
0cde98  mov [-r0],r7
0cde9a  mov [-r0],r6
0cde9c  mov r9,0xd008
0cdea0  mov r7,#0x0
0cdea2  jb 0xfd36.0x0,0x0cdeaa
0cdea6  jmpa cc_UC,0x0ce2ae
0cdeaa  LAB_0cdeaa: mov r4,0x6786
0cdeae  mov r5,[r4]
0cdeb0  shr r5,#0x4
0cdeb2  and r5,#0x1
0cdeb4  cmp r5,#0x0
0cdeb6  bmovn 0xff10.0x6,0xff10.0x3
0cdeba  jnb 0xff10.0x6,0x0cdeda
0cdebe  jnb 0xfdb2.0x9,0x0cdee0
0cdec2  jb 0xfdb6.0x6,0x0cdee0
0cdec6  movb RL4,[r9+#0x86]
0cdeca  movbz r4,RL4
0cdecc  movb RL5,[r9+#0x88]
0cded0  movbz r5,RL5
0cded2  add r4,r5
0cded4  mov [r9+#0x170],r4
0cded8  jmpr cc_UC,0x0cdee0
0cdeda  LAB_0cdeda: mov r4,#0x0
0cdedc  mov [r9+#0x170],r4
0cdee0  LAB_0cdee0: jnb 0xfd4a.0x3,0x0cdee8
0cdee4  jmpa cc_UC,0x0ce2aa
0cdee8  LAB_0cdee8: jb 0xfd5c.0x8,0x0cdef0
0cdeec  jmpa cc_UC,0x0ce2aa
0cdef0  LAB_0cdef0: mov r6,r9
0cdef2  add r6,#0x152
0cdef6  mov r4,[r6]
0cdef8  cmp r4,#0x4
0cdefa  jmpa cc_UGT,0x0ce1ea
0cdefe  shl r4,#0x1
0cdf00  add r4,#0x767e
0cdf04  mov r4,[r4]
0cdf06  jmpi cc_UC,[r4]
0ce1ea  LAB_0ce1ea: mov r4,#0x4
0ce1ec  mov [r6],r4
0ce1ee  mov r4,[r6]
0ce1f0  cmp r4,#0x4
0ce1f2  jmpr cc_UGT,0x0ce290
0ce1f4  shl r4,#0x1
0ce1f6  add r4,#0x7688
0ce1fa  mov r4,[r4]
0ce1fc  jmpi cc_UC,[r4]
0ce290  LAB_0ce290: mov r4,#0x4
0ce292  mov [r9+#0x152],r4
0ce296  jb 0xfd4a.0x3,0x0ce2aa
0ce29a  mov r12,#0x71
0ce29e  mov r13,r7
0ce2a0  mov r14,#0x1
0ce2a2  calls 0x0ae4fc
0ce2a6  bmov 0xfdb4.0x4,0xff10.0x6
0ce2aa  LAB_0ce2aa: bxor 0xfd5c.0x8,0xfd1e.0x0
0ce2ae  LAB_0ce2ae: mov r6,[r0+]
0ce2b0  mov r7,[r0+]
0ce2b2  mov r8,[r0+]
0ce2b4  mov r9,[r0+]
0ce2b6  rets
*/
