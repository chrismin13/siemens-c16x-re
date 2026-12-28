// mon_load_plaus_init @ 0a517e  (106 bytes)

/* WARNING: Removing unreachable block (ram,0x0a51ce) */
/* WARNING: Removing unreachable block (ram,0x0a51ae) */
/* WARNING: Removing unreachable block (ram,0x0a5186) */
/* WARNING: Removing unreachable block (ram,0x0a519a) */
/* WARNING: Removing unreachable block (ram,0x0a51c2) */
/* WARNING: Removing unreachable block (ram,0x0a51e2) */
/* init for mon_load_plaus_check: 0xCC70/0xCC72, 0xC1C2/C1C6, counters 0xC1C4/C1C5, faults
   0xFD22.4/.5 */

void mon_load_plaus_init(void)

{
  v_mon_load_model_f = 0;
  DAT_00cc72 = 0xffff;
  v_mon_load_cnt = 0;
  DAT_00c1c7 = 0xff;
  v_mon_load_main = 0;
  DAT_00c1c6 = 0xff;
  v_mon_faults_b = v_mon_faults_b & 0xffcf;
  v_mon_faults_cpl = v_mon_faults_cpl | 0xc0;
  v_mon_tps_cnt = 0;
  DAT_00c1c8 = 0xff;
  return;
}


/* ---- disassembly ----
0a517e  bclr 0xfd22.0x4
0a5180  bset 0xfdfa.0x6
0a5182  jnb 0xfd22.0x4,0x0a518a
0a5186  bset 0xfd94.0x7
0a5188  bclr 0xfdfe.0xb
0a518a  LAB_0a518a: mov 0xcc70,0xff1c
0a518e  mov 0xcc72,0xff1e
0a5192  mov r12,0xcc70
0a5196  cmp r12,#0x0
0a5198  jmpr cc_EQ,0x0a519e
0a519a  bset 0xfd94.0x7
0a519c  bclr 0xfdfe.0xb
0a519e  LAB_0a519e: movb 0xc1c4,0xff1c
0a51a2  movb 0xc1c7,0xff1e
0a51a6  movb RL1,0xc1c4
0a51aa  cmpb RL1,#0x0
0a51ac  jmpr cc_EQ,0x0a51b2
0a51ae  bset 0xfd94.0x7
0a51b0  bclr 0xfdfe.0xb
0a51b2  LAB_0a51b2: movb 0xc1c2,0xff1c
0a51b6  movb 0xc1c6,0xff1e
0a51ba  movb RL1,0xc1c2
0a51be  cmpb RL1,#0x0
0a51c0  jmpr cc_EQ,0x0a51c6
0a51c2  bset 0xfd94.0x7
0a51c4  bclr 0xfdfe.0xb
0a51c6  LAB_0a51c6: bclr 0xfd22.0x5
0a51c8  bset 0xfdfa.0x7
0a51ca  jnb 0xfd22.0x5,0x0a51d2
0a51ce  bset 0xfd94.0x7
0a51d0  bclr 0xfdfe.0xb
0a51d2  LAB_0a51d2: movb 0xc1c5,0xff1c
0a51d6  movb 0xc1c8,0xff1e
0a51da  movb RL1,0xc1c5
0a51de  cmpb RL1,#0x0
0a51e0  jmpr cc_EQ,0x0a51e6
0a51e2  bset 0xfd94.0x7
0a51e4  bclr 0xfdfe.0xb
0a51e6  LAB_0a51e6: rets
*/
