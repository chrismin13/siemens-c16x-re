// imm_limp_postrun_eval @ 0b66d8  (180 bytes)

/* Post-run evaluation of PATS limp-restart allowance (0xFDFE.5, 0xD7FF < 0xF191C, 0xD7FE) and NVM
   lock management */

void imm_limp_postrun_eval(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  
  cVar1 = v_imm_paired_nvm;
  if (cVar1 == '\x01') {
    uVar3 = v_imm_sec_flags;
    if (((char)((uVar3 & 0x10) >> 4) == '\x01') ||
       ((uVar3 = v_imm_sec_flags, (char)((uVar3 & 0x20) >> 5) == '\x01' &&
        ((bVar2 = DAT_00d7ff, DAT_0f191c <= bVar2 || (cVar1 = DAT_00d7fe, cVar1 == '\0')))))) {
      uVar3 = v_imm_sec_flags;
      if ((char)((uVar3 & 0x20) >> 5) == '\x01') {
        uVar3 = v_imm_sec_flags;
        if ((uVar3 & 0x20) != 0) {
          uVar3 = v_imm_sec_flags;
          v_imm_sec_flags = uVar3 & 0xffdf;
          DAT_00e7b0 = 1;
          DAT_00e7b1 = 2;
          nvm_lock_dispatch(1);
        }
        bVar2 = DAT_00d7f8;
        DAT_00d7f8 = bVar2 & 0xf7;
      }
    }
    else {
      uVar3 = v_imm_sec_flags;
      if ((uVar3 & 0x20) == 0) {
        uVar3 = v_imm_sec_flags;
        if ((uVar3 & 0x20) == 0) {
          uVar3 = v_imm_sec_flags;
          v_imm_sec_flags = uVar3 | 0x20;
          DAT_00e7b0 = 2;
          DAT_00e7b1 = 3;
          nvm_lock_dispatch(0);
        }
        DAT_00d7fe = DAT_0f1a9e;
        bVar2 = DAT_00d7f6;
        DAT_00d7f6 = bVar2 | 0x80;
        DAT_00d7ff = 0;
        bVar2 = DAT_00d7f8;
        DAT_00d7f8 = bVar2 & 0xf7;
      }
      else {
        bVar2 = DAT_00d7f6;
        DAT_00d7f6 = bVar2 | 0x80;
      }
    }
  }
  uVar3 = v_imm_sec_flags;
  v_imm_sec_flags = uVar3 & 0xffbf;
  DAT_00e7b2 = 1;
  DAT_00e7b3 = 2;
  uVar3 = v_imm_ctrl_flags;
  if ((uVar3 & 0x2000) != 0) {
    uVar3 = v_imm_ctrl_flags;
    v_imm_ctrl_flags = uVar3 & 0xdfff;
  }
  return;
}


/* ---- disassembly ----
0b66d8  movb RL4,0xd7d0
0b66dc  cmpb RL4,#0x1
0b66de  jmpr cc_NE,0x0b6776
0b66e0  movb RL5,#0x0
0b66e2  bmov r5.0x0,0xfdfe.0x4
0b66e6  cmpb RL5,#0x1
0b66e8  jmpr cc_EQ,0x0b6706
0b66ea  movb RL5,#0x0
0b66ec  bmov r5.0x0,0xfdfe.0x5
0b66f0  cmpb RL5,#0x1
0b66f2  jmpr cc_NE,0x0b6712
0b66f4  movb RL5,0xd7ff
0b66f8  cmpb RL5,0x191c
0b66fc  jmpr cc_NC,0x0b6706
0b66fe  movb RL3,0xd7fe
0b6702  cmpb RL3,#0x0
0b6704  jmpr cc_NE,0x0b6712
0b6706  LAB_0b6706: movb RL4,#0x0
0b6708  bmov r4.0x0,0xfdfe.0x5
0b670c  cmpb RL4,#0x1
0b670e  jmpr cc_NE,0x0b6776
0b6710  jmpr cc_UC,0x0b6756
0b6712  LAB_0b6712: jb 0xfdfe.0x5,0x0b674c
0b6716  jb 0xfdfe.0x5,0x0b672e
0b671a  bset 0xfdfe.0x5
0b671c  movb RL4,#0x2
0b671e  movb 0xe7b0,RL4
0b6722  movb RL5,#0x3
0b6724  movb 0xe7b1,RL5
0b6728  mov r12,#0x0
0b672a  calls 0x0e82f0
0b672e  LAB_0b672e: movb RL4,0x1a9e
0b6732  movb 0xd7fe,RL4
0b6736  movb RL5,#0x80
0b673a  orb 0xd7f6,RL5
0b673e  movb 0xd7ff,0xff1c
0b6742  movb RL3,#0xf7
0b6746  andb 0xd7f8,RL3
0b674a  jmpr cc_UC,0x0b6776
0b674c  LAB_0b674c: movb RL4,#0x80
0b6750  orb 0xd7f6,RL4
0b6754  jmpr cc_UC,0x0b6776
0b6756  LAB_0b6756: jnb 0xfdfe.0x5,0x0b676e
0b675a  bclr 0xfdfe.0x5
0b675c  movb RL4,#0x1
0b675e  movb 0xe7b0,RL4
0b6762  movb RL5,#0x2
0b6764  movb 0xe7b1,RL5
0b6768  mov r12,#0x1
0b676a  calls 0x0e82f0
0b676e  LAB_0b676e: movb RL4,#0xf7
0b6772  andb 0xd7f8,RL4
0b6776  LAB_0b6776: bclr 0xfdfe.0x6
0b6778  movb RL4,#0x1
0b677a  movb 0xe7b2,RL4
0b677e  movb RL5,#0x2
0b6780  movb 0xe7b3,RL5
0b6784  jnb 0xfdec.0xd,0x0b678a
0b6788  bclr 0xfdec.0xd
0b678a  LAB_0b678a: rets
*/
