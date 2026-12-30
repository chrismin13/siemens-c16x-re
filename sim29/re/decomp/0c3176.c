// lam_cl_ect_enable_check @ 0c3176  (72 bytes)

/* 100 ms (0d394c) check ECT 0xE30E vs start-ECT closed-loop enable curves 0x9326C/0x93274 -> set
   0xFD48.7/.8 */

void lam_cl_ect_enable_check(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  byte bVar4;
  
  uVar3 = v_eng_state_flags;
  if (((uVar3 & 0x100) == 0) && (uVar3 = v_eng_state_flags, (uVar3 & 0x200) == 0)) {
    uVar3 = v_eng_state_flags;
    if ((uVar3 & 0x400) == 0) {
      uVar3 = v_knk_flags_b;
      if ((uVar3 & 0x80) == 0) {
        uVar2 = v_ect_at_start;
        bVar4 = lib_step1d_u8_x8(0x726c,uVar2);
        bVar1 = v_ect;
        if (bVar4 < bVar1) {
          uVar3 = v_knk_flags_b;
          v_knk_flags_b = uVar3 | 0x80;
        }
      }
    }
    else {
      uVar3 = v_knk_flags_b;
      if ((uVar3 & 0x100) == 0) {
        uVar2 = v_ect_at_start;
        bVar4 = lib_step1d_u8_x8(0x7274,uVar2);
        bVar1 = v_ect;
        if (bVar4 < bVar1) {
          uVar3 = v_knk_flags_b;
          v_knk_flags_b = uVar3 | 0x100;
        }
      }
    }
  }
  return;
}


/* ---- disassembly ----
0c3176  mov [-r0],r6
0c3178  jb 0xfd30.0x8,0x0c31ba
0c317c  jb 0xfd30.0x9,0x0c31ba
0c3180  jnb 0xfd30.0xa,0x0c31a0
0c3184  jb 0xfd48.0x8,0x0c31ba
0c3188  mov r12,#0x7274
0c318c  movbz r13,0xe310
0c3190  calls 0x09836c
0c3194  movb RL6,RL4
0c3196  cmpb RL6,0xe30e
0c319a  jmpr cc_NC,0x0c31ba
0c319c  bset 0xfd48.0x8
0c319e  jmpr cc_UC,0x0c31ba
0c31a0  LAB_0c31a0: jb 0xfd48.0x7,0x0c31ba
0c31a4  mov r12,#0x726c
0c31a8  movbz r13,0xe310
0c31ac  calls 0x09836c
0c31b0  movb RL6,RL4
0c31b2  cmpb RL6,0xe30e
0c31b6  jmpr cc_NC,0x0c31ba
0c31b8  bset 0xfd48.0x7
0c31ba  LAB_0c31ba: mov r6,[r0+]
0c31bc  rets
*/
