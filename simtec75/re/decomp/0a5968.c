// mon_ext_tq_init @ 0a5968  (266 bytes)

/* WARNING: Removing unreachable block (ram,0x0a5a60) */
/* WARNING: Removing unreachable block (ram,0x0a5a30) */
/* WARNING: Removing unreachable block (ram,0x0a5a08) */
/* WARNING: Removing unreachable block (ram,0x0a59e8) */
/* WARNING: Removing unreachable block (ram,0x0a59c8) */
/* WARNING: Removing unreachable block (ram,0x0a5998) */
/* WARNING: Removing unreachable block (ram,0x0a5978) */
/* WARNING: Removing unreachable block (ram,0x0a5984) */
/* WARNING: Removing unreachable block (ram,0x0a59ac) */
/* WARNING: Removing unreachable block (ram,0x0a59dc) */
/* WARNING: Removing unreachable block (ram,0x0a59fc) */
/* WARNING: Removing unreachable block (ram,0x0a5a1c) */
/* WARNING: Removing unreachable block (ram,0x0a5a4c) */
/* WARNING: Removing unreachable block (ram,0x0a5a6c) */
/* init for mon_ext_tq_check: clears 0xC796-0xC7A9, reloads timeouts 0x73A42/0x73A40 (50), clears
   0xFD36.8-.11 */

void mon_ext_tq_init(void)

{
  v_mon_esp_tq_inc = 0;
  DAT_00c79d = 0xff;
  DAT_00c797 = 0;
  DAT_00c79e = 0xff;
  DAT_00c79a = 0;
  DAT_00c79f = 0xff;
  DAT_00c79b = c_mon_esp_timeout;
  DAT_00c7a0 = ~c_mon_esp_timeout;
  DAT_00c79c = 0;
  DAT_00c7a1 = 0xff;
  v_mon_tcu_tq_inc = 0;
  DAT_00c7a2 = 0xff;
  v_mon_faults_cpl = v_mon_faults_cpl | 0xe000;
  DAT_00c799 = 0;
  DAT_00c7a3 = 0xff;
  DAT_00c7a4 = 0;
  DAT_00c7a7 = 0xff;
  DAT_00c7a5 = c_mon_tcu_timeout;
  DAT_00c7a8 = ~c_mon_tcu_timeout;
  DAT_00c7a6 = 0;
  DAT_00c7a9 = 0xff;
  v_can_flags = v_can_flags & 0xf0ff;
  v_mon_faults_cpl2 = v_mon_faults_cpl2 | 1;
  return;
}


/* ---- disassembly ----
0a5968  movb 0xc796,0xff1c
0a596c  movb 0xc79d,0xff1e
0a5970  movb RL1,0xc796
0a5974  cmpb RL1,#0x0
0a5976  jmpr cc_EQ,0x0a597c
0a5978  bset 0xfd94.0x7
0a597a  bclr 0xfdfe.0xb
0a597c  LAB_0a597c: bclr 0xfd36.0x8
0a597e  bset 0xfdfa.0xd
0a5980  jnb 0xfd36.0x8,0x0a5988
0a5984  bset 0xfd94.0x7
0a5986  bclr 0xfdfe.0xb
0a5988  LAB_0a5988: movb 0xc797,0xff1c
0a598c  movb 0xc79e,0xff1e
0a5990  movb RL1,0xc797
0a5994  cmpb RL1,#0x0
0a5996  jmpr cc_EQ,0x0a599c
0a5998  bset 0xfd94.0x7
0a599a  bclr 0xfdfe.0xb
0a599c  LAB_0a599c: movb 0xc79a,0xff1c
0a59a0  movb 0xc79f,0xff1e
0a59a4  movb RL1,0xc79a
0a59a8  cmpb RL1,#0x0
0a59aa  jmpr cc_EQ,0x0a59b0
0a59ac  bset 0xfd94.0x7
0a59ae  bclr 0xfdfe.0xb
0a59b0  LAB_0a59b0: movb RL1,0x3a42
0a59b4  movb 0xc79b,RL1
0a59b8  cplb RL1
0a59ba  movb 0xc7a0,RL1
0a59be  movb RL2,0xc79b
0a59c2  cmpb RL2,0x3a42
0a59c6  jmpr cc_EQ,0x0a59cc
0a59c8  bset 0xfd94.0x7
0a59ca  bclr 0xfdfe.0xb
0a59cc  LAB_0a59cc: movb 0xc79c,0xff1c
0a59d0  movb 0xc7a1,0xff1e
0a59d4  movb RL1,0xc79c
0a59d8  cmpb RL1,#0x0
0a59da  jmpr cc_EQ,0x0a59e0
0a59dc  bset 0xfd94.0x7
0a59de  bclr 0xfdfe.0xb
0a59e0  LAB_0a59e0: bclr 0xfd36.0xa
0a59e2  bset 0xfdfa.0xe
0a59e4  jnb 0xfd36.0xa,0x0a59ec
0a59e8  bset 0xfd94.0x7
0a59ea  bclr 0xfdfe.0xb
0a59ec  LAB_0a59ec: movb 0xc798,0xff1c
0a59f0  movb 0xc7a2,0xff1e
0a59f4  movb RL1,0xc798
0a59f8  cmpb RL1,#0x0
0a59fa  jmpr cc_EQ,0x0a5a00
0a59fc  bset 0xfd94.0x7
0a59fe  bclr 0xfdfe.0xb
0a5a00  LAB_0a5a00: bclr 0xfd36.0x9
0a5a02  bset 0xfdfa.0xf
0a5a04  jnb 0xfd36.0x9,0x0a5a0c
0a5a08  bset 0xfd94.0x7
0a5a0a  bclr 0xfdfe.0xb
0a5a0c  LAB_0a5a0c: movb 0xc799,0xff1c
0a5a10  movb 0xc7a3,0xff1e
0a5a14  movb RL1,0xc799
0a5a18  cmpb RL1,#0x0
0a5a1a  jmpr cc_EQ,0x0a5a20
0a5a1c  bset 0xfd94.0x7
0a5a1e  bclr 0xfdfe.0xb
0a5a20  LAB_0a5a20: movb 0xc7a4,0xff1c
0a5a24  movb 0xc7a7,0xff1e
0a5a28  movb RL1,0xc7a4
0a5a2c  cmpb RL1,#0x0
0a5a2e  jmpr cc_EQ,0x0a5a34
0a5a30  bset 0xfd94.0x7
0a5a32  bclr 0xfdfe.0xb
0a5a34  LAB_0a5a34: movb RL1,0x3a40
0a5a38  movb 0xc7a5,RL1
0a5a3c  cplb RL1
0a5a3e  movb 0xc7a8,RL1
0a5a42  movb RL2,0xc7a5
0a5a46  cmpb RL2,0x3a40
0a5a4a  jmpr cc_EQ,0x0a5a50
0a5a4c  bset 0xfd94.0x7
0a5a4e  bclr 0xfdfe.0xb
0a5a50  LAB_0a5a50: movb 0xc7a6,0xff1c
0a5a54  movb 0xc7a9,0xff1e
0a5a58  movb RL1,0xc7a6
0a5a5c  cmpb RL1,#0x0
0a5a5e  jmpr cc_EQ,0x0a5a64
0a5a60  bset 0xfd94.0x7
0a5a62  bclr 0xfdfe.0xb
0a5a64  LAB_0a5a64: bclr 0xfd36.0xb
0a5a66  bset 0xfdfc.0x0
0a5a68  jnb 0xfd36.0xb,0x0a5a70
0a5a6c  bset 0xfd94.0x7
0a5a6e  bclr 0xfdfe.0xb
0a5a70  LAB_0a5a70: rets
*/
