// mon_cruise_init @ 0a5fa0  (190 bytes)

/* WARNING: Removing unreachable block (ram,0x0a6044) */
/* WARNING: Removing unreachable block (ram,0x0a6014) */
/* WARNING: Removing unreachable block (ram,0x0a5fec) */
/* WARNING: Removing unreachable block (ram,0x0a5fcc) */
/* WARNING: Removing unreachable block (ram,0x0a5fb4) */
/* WARNING: Removing unreachable block (ram,0x0a5fa8) */
/* WARNING: Removing unreachable block (ram,0x0a5fc0) */
/* WARNING: Removing unreachable block (ram,0x0a5fd8) */
/* WARNING: Removing unreachable block (ram,0x0a6000) */
/* WARNING: Removing unreachable block (ram,0x0a6030) */
/* WARNING: Removing unreachable block (ram,0x0a6058) */
/* init for mon_cruise_check: clears 0xFD3E.5-.9, counters 0xC7CC-0xC7D7, reloads 0x73A41 (4) */

void mon_cruise_init(void)

{
  v_cru_flags2 = v_cru_flags2 & 0xfc1f;
  v_mon_faults_cpl2 = v_mon_faults_cpl2 | 0x3e;
  v_mon_cruise_tq = 0;
  DAT_00c7d2 = 0xff;
  DAT_00c7cd = 0;
  DAT_00c7d3 = 0xff;
  DAT_00c7cf = 0;
  DAT_00c7d4 = 0xff;
  DAT_00c7d0 = c_mon_cruise_alive_tmout;
  DAT_00c7d5 = ~c_mon_cruise_alive_tmout;
  DAT_00c7ce = 0;
  DAT_00c7d7 = 0xff;
  DAT_00c7d1 = 0;
  DAT_00c7d6 = 0xff;
  return;
}


/* ---- disassembly ----
0a5fa0  bclr 0xfd3e.0x7
0a5fa2  bset 0xfdfc.0x1
0a5fa4  jnb 0xfd3e.0x7,0x0a5fac
0a5fa8  bset 0xfd94.0x7
0a5faa  bclr 0xfdfe.0xb
0a5fac  LAB_0a5fac: bclr 0xfd3e.0x5
0a5fae  bset 0xfdfc.0x2
0a5fb0  jnb 0xfd3e.0x5,0x0a5fb8
0a5fb4  bset 0xfd94.0x7
0a5fb6  bclr 0xfdfe.0xb
0a5fb8  LAB_0a5fb8: bclr 0xfd3e.0x6
0a5fba  bset 0xfdfc.0x3
0a5fbc  jnb 0xfd3e.0x6,0x0a5fc4
0a5fc0  bset 0xfd94.0x7
0a5fc2  bclr 0xfdfe.0xb
0a5fc4  LAB_0a5fc4: bclr 0xfd3e.0x8
0a5fc6  bset 0xfdfc.0x4
0a5fc8  jnb 0xfd3e.0x8,0x0a5fd0
0a5fcc  bset 0xfd94.0x7
0a5fce  bclr 0xfdfe.0xb
0a5fd0  LAB_0a5fd0: bclr 0xfd3e.0x9
0a5fd2  bset 0xfdfc.0x5
0a5fd4  jnb 0xfd3e.0x9,0x0a5fdc
0a5fd8  bset 0xfd94.0x7
0a5fda  bclr 0xfdfe.0xb
0a5fdc  LAB_0a5fdc: movb 0xc7cc,0xff1c
0a5fe0  movb 0xc7d2,0xff1e
0a5fe4  movb RL1,0xc7cc
0a5fe8  cmpb RL1,#0x0
0a5fea  jmpr cc_EQ,0x0a5ff0
0a5fec  bset 0xfd94.0x7
0a5fee  bclr 0xfdfe.0xb
0a5ff0  LAB_0a5ff0: movb 0xc7cd,0xff1c
0a5ff4  movb 0xc7d3,0xff1e
0a5ff8  movb RL1,0xc7cd
0a5ffc  cmpb RL1,#0x0
0a5ffe  jmpr cc_EQ,0x0a6004
0a6000  bset 0xfd94.0x7
0a6002  bclr 0xfdfe.0xb
0a6004  LAB_0a6004: movb 0xc7cf,0xff1c
0a6008  movb 0xc7d4,0xff1e
0a600c  movb RL1,0xc7cf
0a6010  cmpb RL1,#0x0
0a6012  jmpr cc_EQ,0x0a6018
0a6014  bset 0xfd94.0x7
0a6016  bclr 0xfdfe.0xb
0a6018  LAB_0a6018: movb RL1,0x3a41
0a601c  movb 0xc7d0,RL1
0a6020  cplb RL1
0a6022  movb 0xc7d5,RL1
0a6026  movb RL2,0xc7d0
0a602a  cmpb RL2,0x3a41
0a602e  jmpr cc_EQ,0x0a6034
0a6030  bset 0xfd94.0x7
0a6032  bclr 0xfdfe.0xb
0a6034  LAB_0a6034: movb 0xc7ce,0xff1c
0a6038  movb 0xc7d7,0xff1e
0a603c  movb RL1,0xc7ce
0a6040  cmpb RL1,#0x0
0a6042  jmpr cc_EQ,0x0a6048
0a6044  bset 0xfd94.0x7
0a6046  bclr 0xfdfe.0xb
0a6048  LAB_0a6048: movb 0xc7d1,0xff1c
0a604c  movb 0xc7d6,0xff1e
0a6050  movb RL1,0xc7d1
0a6054  cmpb RL1,#0x0
0a6056  jmpr cc_EQ,0x0a605c
0a6058  bset 0xfd94.0x7
0a605a  bclr 0xfdfe.0xb
0a605c  LAB_0a605c: rets
*/
