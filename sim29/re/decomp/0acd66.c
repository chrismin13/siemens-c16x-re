// eng_task_28_100ms @ 0acd66  (34 bytes)

/* Task 0x28 (Q1 100 ms): checks 0xC92A==0xFFFF, calls 0a7942 if 0xFD24.12 set, calls empty stub
   sys_stub_0d23ae if !0xFD70.7 */

ushort eng_task_28_100ms(void)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  
  sVar1 = v_eng_run_time_100ms;
  uVar3 = (ushort)(sVar1 == -1);
  uVar2 = v_can_cat_flags_fd24;
  if ((uVar2 & 0x1000) != 0) {
    uVar3 = cat_heat_timer_chk();
  }
  uVar2 = DAT_00fd70;
  if ((uVar2 & 0x80) == 0) {
    uVar3 = sys_stub_0d23ae();
  }
  return uVar3;
}


/* ---- disassembly ----
0acd66  mov r4,0xc92a
0acd6a  cmp r4,#0xffff
0acd6e  jmpr cc_NE,0x0acd74
0acd70  mov r5,#0x1
0acd72  jmpr cc_UC,0x0acd76
0acd74  LAB_0acd74: mov r5,#0x0
0acd76  LAB_0acd76: jnb 0xfd24.0xc,0x0acd7e
0acd7a  calls 0x0a7942
0acd7e  LAB_0acd7e: jb 0xfd70.0x7,0x0acd86
0acd82  calls 0x0d23ae
0acd86  LAB_0acd86: rets
*/
