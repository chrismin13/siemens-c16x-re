// mon_min_tq_init @ 0a8260  (114 bytes)

/* WARNING: Removing unreachable block (ram,0x0a82a4) */
/* WARNING: Removing unreachable block (ram,0x0a827c) */
/* WARNING: Removing unreachable block (ram,0x0a8268) */
/* WARNING: Removing unreachable block (ram,0x0a8290) */
/* WARNING: Removing unreachable block (ram,0x0a82cc) */
/* init for mon_min_tq_check: clears 0xE5D6, counters 0xCB96/CB97, seeds 0xE5E4 =
   0x90A36(0xE13C)-0x8000 */

void mon_min_tq_init(void)

{
  short sVar1;
  
  v_tq_flags = v_tq_flags & 0xffdf;
  v_mon_tq_min = 0;
  DAT_00e5e6 = 0xffff;
  v_mon_min_cnt = 0;
  DAT_00cb9a = 0xff;
  DAT_00cb96 = 0;
  DAT_00cb9b = 0xff;
  DAT_00fdfe = DAT_00fdfe | 0x400;
  sVar1 = lib_map1d_u16_x16(0x8a36,v_mon_rpm_ratio);
  v_mon_antistall_k_f = sVar1 + 0x8000U;
  DAT_00e5e8 = ~(sVar1 + 0x8000U);
  return;
}


/* ---- disassembly ----
0a8260  bclr 0xfd70.0x5
0a8262  bset 0xfdfe.0xa
0a8264  jnb 0xfd70.0x5,0x0a826c
0a8268  bset 0xfd94.0x7
0a826a  bclr 0xfdfe.0xb
0a826c  LAB_0a826c: mov 0xe5d6,0xff1c
0a8270  mov 0xe5e6,0xff1e
0a8274  mov r12,0xe5d6
0a8278  cmp r12,#0x0
0a827a  jmpr cc_EQ,0x0a8280
0a827c  bset 0xfd94.0x7
0a827e  bclr 0xfdfe.0xb
0a8280  LAB_0a8280: movb 0xcb97,0xff1c
0a8284  movb 0xcb9a,0xff1e
0a8288  movb RL1,0xcb97
0a828c  cmpb RL1,#0x0
0a828e  jmpr cc_EQ,0x0a8294
0a8290  bset 0xfd94.0x7
0a8292  bclr 0xfdfe.0xb
0a8294  LAB_0a8294: movb 0xcb96,0xff1c
0a8298  movb 0xcb9b,0xff1e
0a829c  movb RL1,0xcb96
0a82a0  cmpb RL1,#0x0
0a82a2  jmpr cc_EQ,0x0a82a8
0a82a4  bset 0xfd94.0x7
0a82a6  bclr 0xfdfe.0xb
0a82a8  LAB_0a82a8: mov r12,#0x8a36
0a82ac  mov r13,0xe13c
0a82b0  calls 0x0a363a
0a82b4  sub r4,#0x8000
0a82b8  mov r12,r4
0a82ba  mov 0xe5e4,r12
0a82be  mov r13,r12
0a82c0  cpl r13
0a82c2  mov 0xe5e8,r13
0a82c6  cmp r12,0xe5e4
0a82ca  jmpr cc_EQ,0x0a82d0
0a82cc  bset 0xfd94.0x7
0a82ce  bclr 0xfdfe.0xb
0a82d0  LAB_0a82d0: rets
*/
