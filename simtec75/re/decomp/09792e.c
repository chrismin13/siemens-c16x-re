// sys_stack_check @ 09792e  (62 bytes)

/* task 0x8F (1 s): counts untouched stack fill pattern -> v_sysstack_free (0xF988, from 0xF220,
   pattern 0x7D7F) and v_userstack_free (0xF98A, from 0xE012, pattern 0x7F7D) */

void sys_stack_check(void)

{
  short *psVar1;
  short *psVar2;
  
  psVar1 = (short *)0xf220;
  do {
    psVar2 = psVar1;
    if (*psVar2 != 0x7d7f) break;
    psVar1 = psVar2 + 1;
  } while (psVar2 + 1 != (short *)0xf2bc);
  v_sysstack_free = psVar2 + 0x6f1;
  psVar1 = (short *)0xe012;
  do {
    psVar2 = psVar1;
    if (*psVar2 != 0x7f7d) break;
    psVar1 = psVar2 + 1;
  } while (psVar2 + 1 != (short *)0xe092);
  v_userstack_free = psVar2 + 0xff8;
  return;
}


/* ---- disassembly ----
09792e  push r2
097930  push r3
097932  mov r2,#0xf220
097936  mov r3,#0x7d7f
09793a  LAB_09793a: cmp r3,[r2+]
09793c  jmpr cc_NE,0x097944
09793e  cmp r2,#0xf2bc
097942  jmpr cc_NE,0x09793a
097944  LAB_097944: sub r2,#0xf220
097948  mov 0xf988,r2
09794c  mov r2,#0xe012
097950  mov r3,#0x7f7d
097954  LAB_097954: cmp r3,[r2+]
097956  jmpr cc_NE,0x09795e
097958  cmp r2,#0xe092
09795c  jmpr cc_NE,0x097954
09795e  LAB_09795e: sub r2,#0xe012
097962  mov 0xf98a,r2
097966  pop r3
097968  pop r2
09796a  rets
*/
