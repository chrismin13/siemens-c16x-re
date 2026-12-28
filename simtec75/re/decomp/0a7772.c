// mon_idle_tq_init @ 0a7772  (344 bytes)

/* WARNING: Removing unreachable block (ram,0x0a789a) */
/* WARNING: Removing unreachable block (ram,0x0a7882) */
/* WARNING: Removing unreachable block (ram,0x0a785a) */
/* WARNING: Removing unreachable block (ram,0x0a7832) */
/* WARNING: Removing unreachable block (ram,0x0a780a) */
/* WARNING: Removing unreachable block (ram,0x0a77e2) */
/* WARNING: Removing unreachable block (ram,0x0a77ba) */
/* WARNING: Removing unreachable block (ram,0x0a7792) */
/* WARNING: Removing unreachable block (ram,0x0a777a) */
/* WARNING: Removing unreachable block (ram,0x0a7786) */
/* WARNING: Removing unreachable block (ram,0x0a77a6) */
/* WARNING: Removing unreachable block (ram,0x0a77ce) */
/* WARNING: Removing unreachable block (ram,0x0a77f6) */
/* WARNING: Removing unreachable block (ram,0x0a781e) */
/* WARNING: Removing unreachable block (ram,0x0a7846) */
/* WARNING: Removing unreachable block (ram,0x0a786e) */
/* WARNING: Removing unreachable block (ram,0x0a788e) */
/* WARNING: Removing unreachable block (ram,0x0a78c4) */
/* init for mon_idle_tq_check: clears 0xCB80-0xCB8B, 0xE532-0xE54C, 0xFD6E.8-.12 */

void mon_idle_tq_init(void)

{
  v_mon_idle_p_cnt = 0;
  DAT_00cb86 = 0xff;
  v_mon_idle_i_cnt = 0;
  DAT_00cb89 = 0xff;
  v_mon_idle_tq_p = 0;
  DAT_00e540 = 0xffff;
  v_mon_idle_tq_i = 0;
  DAT_00e548 = 0xffff;
  v_mon_idle_tq_i_max = 0;
  DAT_00e54a = 0xffff;
  v_mon_idle_tq_p_max = 0;
  DAT_00e544 = 0xffff;
  DAT_00e53e = 0;
  DAT_00e54c = 0xffff;
  DAT_00e53c = 0;
  DAT_00e546 = 0xffff;
  DAT_00cb80 = 0;
  DAT_00cb87 = 0xff;
  DAT_00cb83 = 0;
  DAT_00cb8a = 0xff;
  DAT_00cb82 = 0;
  DAT_00cb88 = 0xff;
  DAT_00cb85 = 0;
  DAT_00cb8b = 0xff;
  v_tq_flags2 = v_tq_flags2 & 0xe0ff;
  DAT_00fdfe = DAT_00fdfe | 0x7c;
  DAT_00e534 = lib_max_s16(v_idle_tq_p,v_idle_tq_spark);
  if ((short)DAT_00e534 < 1) {
    DAT_00e534 = 0;
  }
  DAT_00e542 = ~DAT_00e534;
  return;
}


/* ---- disassembly ----
0a7772  bclr 0xfd6e.0x8
0a7774  bset 0xfdfe.0x2
0a7776  jnb 0xfd6e.0x8,0x0a777e
0a777a  bset 0xfd94.0x7
0a777c  bclr 0xfdfe.0xb
0a777e  LAB_0a777e: bclr 0xfd6e.0xa
0a7780  bset 0xfdfe.0x3
0a7782  jnb 0xfd6e.0xa,0x0a778a
0a7786  bset 0xfd94.0x7
0a7788  bclr 0xfdfe.0xb
0a778a  LAB_0a778a: bclr 0xfd6e.0x9
0a778c  bset 0xfdfe.0x4
0a778e  jnb 0xfd6e.0x9,0x0a7796
0a7792  bset 0xfd94.0x7
0a7794  bclr 0xfdfe.0xb
0a7796  LAB_0a7796: movb 0xcb81,0xff1c
0a779a  movb 0xcb86,0xff1e
0a779e  movb RL1,0xcb81
0a77a2  cmpb RL1,#0x0
0a77a4  jmpr cc_EQ,0x0a77aa
0a77a6  bset 0xfd94.0x7
0a77a8  bclr 0xfdfe.0xb
0a77aa  LAB_0a77aa: movb 0xcb84,0xff1c
0a77ae  movb 0xcb89,0xff1e
0a77b2  movb RL1,0xcb84
0a77b6  cmpb RL1,#0x0
0a77b8  jmpr cc_EQ,0x0a77be
0a77ba  bset 0xfd94.0x7
0a77bc  bclr 0xfdfe.0xb
0a77be  LAB_0a77be: mov 0xe532,0xff1c
0a77c2  mov 0xe540,0xff1e
0a77c6  mov r12,0xe532
0a77ca  cmp r12,#0x0
0a77cc  jmpr cc_EQ,0x0a77d2
0a77ce  bset 0xfd94.0x7
0a77d0  bclr 0xfdfe.0xb
0a77d2  LAB_0a77d2: mov 0xe536,0xff1c
0a77d6  mov 0xe548,0xff1e
0a77da  mov r12,0xe536
0a77de  cmp r12,#0x0
0a77e0  jmpr cc_EQ,0x0a77e6
0a77e2  bset 0xfd94.0x7
0a77e4  bclr 0xfdfe.0xb
0a77e6  LAB_0a77e6: mov 0xe53a,0xff1c
0a77ea  mov 0xe54a,0xff1e
0a77ee  mov r12,0xe53a
0a77f2  cmp r12,#0x0
0a77f4  jmpr cc_EQ,0x0a77fa
0a77f6  bset 0xfd94.0x7
0a77f8  bclr 0xfdfe.0xb
0a77fa  LAB_0a77fa: mov 0xe538,0xff1c
0a77fe  mov 0xe544,0xff1e
0a7802  mov r12,0xe538
0a7806  cmp r12,#0x0
0a7808  jmpr cc_EQ,0x0a780e
0a780a  bset 0xfd94.0x7
0a780c  bclr 0xfdfe.0xb
0a780e  LAB_0a780e: mov 0xe53e,0xff1c
0a7812  mov 0xe54c,0xff1e
0a7816  mov r12,0xe53e
0a781a  cmp r12,#0x0
0a781c  jmpr cc_EQ,0x0a7822
0a781e  bset 0xfd94.0x7
0a7820  bclr 0xfdfe.0xb
0a7822  LAB_0a7822: mov 0xe53c,0xff1c
0a7826  mov 0xe546,0xff1e
0a782a  mov r12,0xe53c
0a782e  cmp r12,#0x0
0a7830  jmpr cc_EQ,0x0a7836
0a7832  bset 0xfd94.0x7
0a7834  bclr 0xfdfe.0xb
0a7836  LAB_0a7836: movb 0xcb80,0xff1c
0a783a  movb 0xcb87,0xff1e
0a783e  movb RL1,0xcb80
0a7842  cmpb RL1,#0x0
0a7844  jmpr cc_EQ,0x0a784a
0a7846  bset 0xfd94.0x7
0a7848  bclr 0xfdfe.0xb
0a784a  LAB_0a784a: movb 0xcb83,0xff1c
0a784e  movb 0xcb8a,0xff1e
0a7852  movb RL1,0xcb83
0a7856  cmpb RL1,#0x0
0a7858  jmpr cc_EQ,0x0a785e
0a785a  bset 0xfd94.0x7
0a785c  bclr 0xfdfe.0xb
0a785e  LAB_0a785e: movb 0xcb82,0xff1c
0a7862  movb 0xcb88,0xff1e
0a7866  movb RL1,0xcb82
0a786a  cmpb RL1,#0x0
0a786c  jmpr cc_EQ,0x0a7872
0a786e  bset 0xfd94.0x7
0a7870  bclr 0xfdfe.0xb
0a7872  LAB_0a7872: movb 0xcb85,0xff1c
0a7876  movb 0xcb8b,0xff1e
0a787a  movb RL1,0xcb85
0a787e  cmpb RL1,#0x0
0a7880  jmpr cc_EQ,0x0a7886
0a7882  bset 0xfd94.0x7
0a7884  bclr 0xfdfe.0xb
0a7886  LAB_0a7886: bclr 0xfd6e.0xb
0a7888  bset 0xfdfe.0x5
0a788a  jnb 0xfd6e.0xb,0x0a7892
0a788e  bset 0xfd94.0x7
0a7890  bclr 0xfdfe.0xb
0a7892  LAB_0a7892: bclr 0xfd6e.0xc
0a7894  bset 0xfdfe.0x6
0a7896  jnb 0xfd6e.0xc,0x0a789e
0a789a  bset 0xfd94.0x7
0a789c  bclr 0xfdfe.0xb
0a789e  LAB_0a789e: mov r12,0xd3b4
0a78a2  mov r13,0xd3b6
0a78a6  calls 0x0a4848
0a78aa  mov r12,r4
0a78ac  cmp r12,#0x0
0a78ae  jmpr cc_SGT,0x0a78b2
0a78b0  mov r12,#0x0
0a78b2  LAB_0a78b2: mov 0xe534,r12
0a78b6  mov r13,r12
0a78b8  cpl r13
0a78ba  mov 0xe542,r13
0a78be  cmp r12,0xe534
0a78c2  jmpr cc_EQ,0x0a78c8
0a78c4  bset 0xfd94.0x7
0a78c6  bclr 0xfdfe.0xb
0a78c8  LAB_0a78c8: rets
*/
