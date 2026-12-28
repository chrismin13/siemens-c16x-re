// io_odrvB_diag_decode @ 0959a2  (226 bytes)

/* Decodes the 2 status bits per output of chip B: instruction for instruction the same as 094db4,
   with its own diagnosis words and the same output-to-diagnosis bit order */

void io_odrvB_diag_decode
               (short param_1,ushort param_2,ushort param_3,ushort param_4,byte unaff_00000000)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = 0;
  uVar1 = (param_4 & 0xff | param_2 << 8) & 0x5555 | ((param_3 & 0xff) << 1 | param_1 << 9) & 0xaaaa
  ;
  uVar2 = ((param_4 & 0xff) >> 1 | (param_2 & 0xff) << 7) & 0x5555 |
          (param_3 & 0xff | param_1 << 8) & 0xaaaa;
  if (DAT_00ce01 == '\0') {
    if (((DAT_00f978 & 0x100) != 0) && ((unaff_00000000 & 1) != 0)) {
      uVar3 = 2;
    }
    if (((DAT_00f978 & 0x200) != 0) && ((unaff_00000000 & 2) != 0)) {
      uVar3 = uVar3 | 8;
    }
  }
  DAT_00f96a = ~(uVar1 & uVar2) & uVar2 | uVar3;
  DAT_00f968 = DAT_00f968 | DAT_00f96a & DAT_00fdf2 & DAT_00f97a;
  DAT_00f96c = DAT_00f96c | ~(uVar1 | uVar2) & DAT_00fdf2 & DAT_00f97a;
  DAT_00f96e = ~(uVar1 | uVar2);
  DAT_00f972 = ~(uVar1 & uVar2) & uVar1;
  DAT_00f970 = DAT_00f970 | DAT_00f972 & DAT_00fdf2 & DAT_00f97a;
  DAT_00f974 = DAT_00f968 | DAT_00f96c | DAT_00f970;
  DAT_00f97c = DAT_00f97a;
  DAT_00f97a = DAT_00fdf2;
  return;
}


/* ---- disassembly ----
0959a2  mov r1,r12
0959a4  mov r2,r14
0959a6  mov r3,r15
0959a8  mov r12,#0x0
0959aa  mov r4,r13
0959ac  movbz r15,RL4
0959ae  shl r15,#0x8
0959b0  movbz r14,RL3
0959b2  or r14,r15
0959b4  and r14,#0x5555
0959b8  movbz r15,RL2
0959ba  shl r15,#0x1
0959bc  movbz r4,RL1
0959be  shl r4,#0x9
0959c0  or r15,r4
0959c2  and r15,#0xaaaa
0959c6  or r14,r15
0959c8  movbz r15,RL3
0959ca  shr r15,#0x1
0959cc  mov r3,r13
0959ce  movbz r3,RL3
0959d0  shl r3,#0x7
0959d2  or r15,r3
0959d4  and r15,#0x5555
0959d8  movbz r1,RL1
0959da  shl r1,#0x8
0959dc  movbz r2,RL2
0959de  or r2,r1
0959e0  and r2,#0xaaaa
0959e4  or r15,r2
0959e6  mov r13,r15
0959e8  mov r15,r14
0959ea  and r15,r13
0959ec  cpl r15
0959ee  movb RL1,0xce01
0959f2  cmpb RL1,#0x0
0959f4  jmpr cc_NE,0x095a16
0959f6  mov r1,0xf978
0959fa  jnb r1.0x8,0x095a06
0959fe  movb RL1,[r0]
095a00  jnb r1.0x0,0x095a06
095a04  mov r12,#0x2
095a06  LAB_095a06: mov r1,0xf978
095a0a  jnb r1.0x9,0x095a16
095a0e  movb RL1,[r0]
095a10  jnb r1.0x1,0x095a16
095a14  bset r12.0x3
095a16  LAB_095a16: mov r1,r15
095a18  and r1,r13
095a1a  or r1,r12
095a1c  mov r12,0xfdf2
095a20  and r12,0xf97a
095a24  mov r2,r1
095a26  and r2,r12
095a28  or 0xf968,r2
095a2c  mov 0xf96a,r1
095a30  mov r12,r14
095a32  or r12,r13
095a34  cpl r12
095a36  mov r13,0xfdf2
095a3a  and r13,0xf97a
095a3e  mov r1,r12
095a40  and r1,r13
095a42  or 0xf96c,r1
095a46  mov 0xf96e,r12
095a4a  mov r12,r15
095a4c  and r12,r14
095a4e  mov r13,0xfdf2
095a52  and r13,0xf97a
095a56  mov r14,r12
095a58  and r14,r13
095a5a  or 0xf970,r14
095a5e  mov 0xf972,r12
095a62  mov r12,0xf968
095a66  or r12,0xf96c
095a6a  or r12,0xf970
095a6e  mov 0xf974,r12
095a72  mov r12,0xf97a
095a76  mov 0xf97c,r12
095a7a  mov r12,0xfdf2
095a7e  mov 0xf97a,r12
095a82  rets
*/
