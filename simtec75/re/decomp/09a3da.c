// sys_wdm_answer_idx @ 09a3da  (36 bytes)

/* Looks up a word in the 10 answers at calibration 0x716F6. Returns its place 0 to 9 in RL4, or
   0xFF when it is none of them */

ushort sys_wdm_answer_idx(short param_1)

{
  ushort uVar1;
  
  uVar1 = 0;
  do {
    if (*(short *)((uint3)((short)&c_wdm_answer_tab + uVar1 * 2 & 0x3fff) + 0x70000) == param_1) {
      return uVar1;
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 < 10);
  return 0xff;
}


/* ---- disassembly ----
09a3da  mov r13,#0x0
09a3dc  LAB_09a3dc: mov r14,r13
09a3de  shl r14,#0x1
09a3e0  extp 0x1c, #0x1
09a3e4  mov r15,[r14+#0x16f6]
09a3e8  cmp r15,r12
09a3ea  jmpr cc_NE,0x09a3f0
09a3ec  mov r4,r13
09a3ee  rets
09a3f0  LAB_09a3f0: add r13,#0x1
09a3f2  cmp r13,#0xa
09a3f6  jmpr cc_C,0x09a3dc
09a3f8  movb RL4,#0xff
09a3fc  rets
*/
