// mon_prep_init @ 0a6856  (572 bytes)

/* WARNING: Removing unreachable block (ram,0x0a6a80) */
/* WARNING: Removing unreachable block (ram,0x0a6a52) */
/* WARNING: Removing unreachable block (ram,0x0a6a14) */
/* WARNING: Removing unreachable block (ram,0x0a69ec) */
/* WARNING: Removing unreachable block (ram,0x0a69c2) */
/* WARNING: Removing unreachable block (ram,0x0a699a) */
/* WARNING: Removing unreachable block (ram,0x0a697a) */
/* WARNING: Removing unreachable block (ram,0x0a694e) */
/* WARNING: Removing unreachable block (ram,0x0a6926) */
/* WARNING: Removing unreachable block (ram,0x0a68fe) */
/* WARNING: Removing unreachable block (ram,0x0a68ce) */
/* WARNING: Removing unreachable block (ram,0x0a68a6) */
/* WARNING: Removing unreachable block (ram,0x0a688e) */
/* WARNING: Removing unreachable block (ram,0x0a6876) */
/* WARNING: Removing unreachable block (ram,0x0a685e) */
/* WARNING: Removing unreachable block (ram,0x0a686a) */
/* WARNING: Removing unreachable block (ram,0x0a6882) */
/* WARNING: Removing unreachable block (ram,0x0a689a) */
/* WARNING: Removing unreachable block (ram,0x0a68ba) */
/* WARNING: Removing unreachable block (ram,0x0a68e2) */
/* WARNING: Removing unreachable block (ram,0x0a6912) */
/* WARNING: Removing unreachable block (ram,0x0a693a) */
/* WARNING: Removing unreachable block (ram,0x0a696e) */
/* WARNING: Removing unreachable block (ram,0x0a6986) */
/* WARNING: Removing unreachable block (ram,0x0a69ae) */
/* WARNING: Removing unreachable block (ram,0x0a69ce) */
/* WARNING: Removing unreachable block (ram,0x0a6a00) */
/* WARNING: Removing unreachable block (ram,0x0a6a32) */
/* WARNING: Removing unreachable block (ram,0x0a6a66) */
/* WARNING: Removing unreachable block (ram,0x0a6a8c) */
/* init for mon_prep: 0xFD5C enable bits, permitted-torque parts 0xE134-0xE158, idle-monitor state
   0xCAB9-0xCAD6, per-cyl ign copies 0xCABD[4] = 0x3F */

void mon_prep_init(void)

{
  byte bVar1;
  
  v_mon_enable = v_mon_enable & 0xf80f;
  v_mon_faults_cpl2 = v_mon_faults_cpl2 | 0x1fc0;
  v_mon_tq_ext_inc = 0;
  DAT_00e142 = 0xffff;
  v_mon_tq_floor = 0;
  DAT_00e144 = 0xffff;
  v_mon_pedal_demand = 0;
  DAT_00cacc = 0xff;
  v_mon_trans_mode = v_trans_mode;
  DAT_00cac9 = ~v_trans_mode;
  v_mon_ign_corr = 0;
  DAT_00caca = 0xff;
  v_mon_ign_raw = 0;
  DAT_00cacb = 0xff;
  DAT_00e138 = 0;
  DAT_00e146 = 0xffff;
  v_mon_revs = 0;
  DAT_00e148 = 0xffff;
  v_idle_revlim_flags = v_idle_revlim_flags & 0xfffe;
  bVar1 = 0;
  do {
    (&v_mon_ign_cyl)[bVar1] = 0x3f;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 4);
  v_mon_faults_cpl2 = v_mon_faults_cpl2 | 0xe000;
  DAT_00cac3 = 0;
  DAT_00cacd = 0xff;
  DAT_00cac4 = 0;
  DAT_00cace = 0xff;
  v_mon_idle_state = 0;
  DAT_00cacf = 0xff;
  v_mon_idle_err_f = 0x80;
  DAT_00cad0 = 0x7f;
  v_mon_idle_target = 0;
  DAT_00e14a = 0xffff;
  v_mon_rpm_ratio = 0;
  DAT_00e14c = 0xffff;
  v_mon_idle_err = 0x80;
  DAT_00cad1 = 0x7f;
  v_mon_idle_target_b = (char)(v_idle_target >> 5);
  v_mon_tq_reserve = 0;
  DAT_00e14e = 0xffff;
  v_mon_min_tq_ofs_zero = 0;
  DAT_00e150 = 0xffff;
  v_mon_idle_mode = 2;
  DAT_00cad2 = 0xfd;
  v_mon_enable = v_mon_enable & 0x27ff | 0x2000;
  DAT_00fdfe = DAT_00fdfe & 0xfffe | 2;
  return;
}


/* ---- disassembly ----
0a6856  bclr 0xfd5c.0x4
0a6858  bset 0xfdfc.0x6
0a685a  jnb 0xfd5c.0x4,0x0a6862
0a685e  bset 0xfd94.0x7
0a6860  bclr 0xfdfe.0xb
0a6862  LAB_0a6862: bclr 0xfd5c.0x5
0a6864  bset 0xfdfc.0x7
0a6866  jnb 0xfd5c.0x5,0x0a686e
0a686a  bset 0xfd94.0x7
0a686c  bclr 0xfdfe.0xb
0a686e  LAB_0a686e: bclr 0xfd5c.0x6
0a6870  bset 0xfdfc.0x8
0a6872  jnb 0xfd5c.0x6,0x0a687a
0a6876  bset 0xfd94.0x7
0a6878  bclr 0xfdfe.0xb
0a687a  LAB_0a687a: bclr 0xfd5c.0x7
0a687c  bset 0xfdfc.0x9
0a687e  jnb 0xfd5c.0x7,0x0a6886
0a6882  bset 0xfd94.0x7
0a6884  bclr 0xfdfe.0xb
0a6886  LAB_0a6886: bclr 0xfd5c.0x8
0a6888  bset 0xfdfc.0xa
0a688a  jnb 0xfd5c.0x8,0x0a6892
0a688e  bset 0xfd94.0x7
0a6890  bclr 0xfdfe.0xb
0a6892  LAB_0a6892: bclr 0xfd5c.0x9
0a6894  bset 0xfdfc.0xb
0a6896  jnb 0xfd5c.0x9,0x0a689e
0a689a  bset 0xfd94.0x7
0a689c  bclr 0xfdfe.0xb
0a689e  LAB_0a689e: bclr 0xfd5c.0xa
0a68a0  bset 0xfdfc.0xc
0a68a2  jnb 0xfd5c.0xa,0x0a68aa
0a68a6  bset 0xfd94.0x7
0a68a8  bclr 0xfdfe.0xb
0a68aa  LAB_0a68aa: mov 0xe134,0xff1c
0a68ae  mov 0xe142,0xff1e
0a68b2  mov r12,0xe134
0a68b6  cmp r12,#0x0
0a68b8  jmpr cc_EQ,0x0a68be
0a68ba  bset 0xfd94.0x7
0a68bc  bclr 0xfdfe.0xb
0a68be  LAB_0a68be: mov 0xe136,0xff1c
0a68c2  mov 0xe144,0xff1e
0a68c6  mov r12,0xe136
0a68ca  cmp r12,#0x0
0a68cc  jmpr cc_EQ,0x0a68d2
0a68ce  bset 0xfd94.0x7
0a68d0  bclr 0xfdfe.0xb
0a68d2  LAB_0a68d2: movb 0xcabb,0xff1c
0a68d6  movb 0xcacc,0xff1e
0a68da  movb RL1,0xcabb
0a68de  cmpb RL1,#0x0
0a68e0  jmpr cc_EQ,0x0a68e6
0a68e2  bset 0xfd94.0x7
0a68e4  bclr 0xfdfe.0xb
0a68e6  LAB_0a68e6: movb RL1,0xcbba
0a68ea  movb 0xcabc,RL1
0a68ee  cplb RL1
0a68f0  movb 0xcac9,RL1
0a68f4  movb RL2,0xcabc
0a68f8  cmpb RL2,0xcbba
0a68fc  jmpr cc_EQ,0x0a6902
0a68fe  bset 0xfd94.0x7
0a6900  bclr 0xfdfe.0xb
0a6902  LAB_0a6902: movb 0xcac1,0xff1c
0a6906  movb 0xcaca,0xff1e
0a690a  movb RL1,0xcac1
0a690e  cmpb RL1,#0x0
0a6910  jmpr cc_EQ,0x0a6916
0a6912  bset 0xfd94.0x7
0a6914  bclr 0xfdfe.0xb
0a6916  LAB_0a6916: movb 0xcac2,0xff1c
0a691a  movb 0xcacb,0xff1e
0a691e  movb RL1,0xcac2
0a6922  cmpb RL1,#0x0
0a6924  jmpr cc_EQ,0x0a692a
0a6926  bset 0xfd94.0x7
0a6928  bclr 0xfdfe.0xb
0a692a  LAB_0a692a: mov 0xe138,0xff1c
0a692e  mov 0xe146,0xff1e
0a6932  mov r12,0xe138
0a6936  cmp r12,#0x0
0a6938  jmpr cc_EQ,0x0a693e
0a693a  bset 0xfd94.0x7
0a693c  bclr 0xfdfe.0xb
0a693e  LAB_0a693e: mov 0xe158,0xff1c
0a6942  mov 0xe148,0xff1e
0a6946  mov r12,0xe158
0a694a  cmp r12,#0x0
0a694c  jmpr cc_EQ,0x0a6952
0a694e  bset 0xfd94.0x7
0a6950  bclr 0xfdfe.0xb
0a6952  LAB_0a6952: bclr 0xfd5e.0x0
0a6954  movb RL1,#0x0
0a6956  LAB_0a6956: movb RL2,#0x3f
0a695a  movbz r12,RL1
0a695c  movb [r12+#0xcabd],RL2
0a6960  addb RL1,#0x1
0a6962  cmpb RL1,#0x4
0a6964  jmpr cc_C,0x0a6956
0a6966  bclr 0xfd5c.0xb
0a6968  bset 0xfdfc.0xd
0a696a  jnb 0xfd5c.0xb,0x0a6972
0a696e  bset 0xfd94.0x7
0a6970  bclr 0xfdfe.0xb
0a6972  LAB_0a6972: bclr 0xfd5c.0xc
0a6974  bset 0xfdfc.0xe
0a6976  jnb 0xfd5c.0xc,0x0a697e
0a697a  bset 0xfd94.0x7
0a697c  bclr 0xfdfe.0xb
0a697e  LAB_0a697e: bclr 0xfd5c.0xf
0a6980  bset 0xfdfc.0xf
0a6982  jnb 0xfd5c.0xf,0x0a698a
0a6986  bset 0xfd94.0x7
0a6988  bclr 0xfdfe.0xb
0a698a  LAB_0a698a: movb 0xcac3,0xff1c
0a698e  movb 0xcacd,0xff1e
0a6992  movb RL1,0xcac3
0a6996  cmpb RL1,#0x0
0a6998  jmpr cc_EQ,0x0a699e
0a699a  bset 0xfd94.0x7
0a699c  bclr 0xfdfe.0xb
0a699e  LAB_0a699e: movb 0xcac4,0xff1c
0a69a2  movb 0xcace,0xff1e
0a69a6  movb RL1,0xcac4
0a69aa  cmpb RL1,#0x0
0a69ac  jmpr cc_EQ,0x0a69b2
0a69ae  bset 0xfd94.0x7
0a69b0  bclr 0xfdfe.0xb
0a69b2  LAB_0a69b2: movb 0xcac5,0xff1c
0a69b6  movb 0xcacf,0xff1e
0a69ba  movb RL1,0xcac5
0a69be  cmpb RL1,#0x0
0a69c0  jmpr cc_EQ,0x0a69c6
0a69c2  bset 0xfd94.0x7
0a69c4  bclr 0xfdfe.0xb
0a69c6  LAB_0a69c6: bset 0xfd5c.0xd
0a69c8  bclr 0xfdfe.0x0
0a69ca  jb 0xfd5c.0xd,0x0a69d2
0a69ce  bset 0xfd94.0x7
0a69d0  bclr 0xfdfe.0xb
0a69d2  LAB_0a69d2: movb RL1,#0x80
0a69d6  movb 0xcac6,RL1
0a69da  movb RL2,#0x7f
0a69de  movb 0xcad0,RL2
0a69e2  movb RL3,0xcac6
0a69e6  cmpb RL3,#0x80
0a69ea  jmpr cc_EQ,0x0a69f0
0a69ec  bset 0xfd94.0x7
0a69ee  bclr 0xfdfe.0xb
0a69f0  LAB_0a69f0: mov 0xe13a,0xff1c
0a69f4  mov 0xe14a,0xff1e
0a69f8  mov r12,0xe13a
0a69fc  cmp r12,#0x0
0a69fe  jmpr cc_EQ,0x0a6a04
0a6a00  bset 0xfd94.0x7
0a6a02  bclr 0xfdfe.0xb
0a6a04  LAB_0a6a04: mov 0xe13c,0xff1c
0a6a08  mov 0xe14c,0xff1e
0a6a0c  mov r12,0xe13c
0a6a10  cmp r12,#0x0
0a6a12  jmpr cc_EQ,0x0a6a18
0a6a14  bset 0xfd94.0x7
0a6a16  bclr 0xfdfe.0xb
0a6a18  LAB_0a6a18: movb RL1,#0x80
0a6a1c  movb 0xcac7,RL1
0a6a20  movb RL2,#0x7f
0a6a24  movb 0xcad1,RL2
0a6a28  movb RL3,0xcac7
0a6a2c  cmpb RL3,#0x80
0a6a30  jmpr cc_EQ,0x0a6a36
0a6a32  bset 0xfd94.0x7
0a6a34  bclr 0xfdfe.0xb
0a6a36  LAB_0a6a36: mov r12,0xe16a
0a6a3a  shr r12,#0x5
0a6a3c  mov r1,r12
0a6a3e  movb 0xcad3,RL1
0a6a42  mov 0xe13e,0xff1c
0a6a46  mov 0xe14e,0xff1e
0a6a4a  mov r12,0xe13e
0a6a4e  cmp r12,#0x0
0a6a50  jmpr cc_EQ,0x0a6a56
0a6a52  bset 0xfd94.0x7
0a6a54  bclr 0xfdfe.0xb
0a6a56  LAB_0a6a56: mov 0xe140,0xff1c
0a6a5a  mov 0xe150,0xff1e
0a6a5e  mov r12,0xe140
0a6a62  cmp r12,#0x0
0a6a64  jmpr cc_EQ,0x0a6a6a
0a6a66  bset 0xfd94.0x7
0a6a68  bclr 0xfdfe.0xb
0a6a6a  LAB_0a6a6a: movb RL1,#0x2
0a6a6c  movb 0xcac8,RL1
0a6a70  movb RL2,#0xfd
0a6a74  movb 0xcad2,RL2
0a6a78  movb RL3,0xcac8
0a6a7c  cmpb RL3,#0x2
0a6a7e  jmpr cc_EQ,0x0a6a84
0a6a80  bset 0xfd94.0x7
0a6a82  bclr 0xfdfe.0xb
0a6a84  LAB_0a6a84: bclr 0xfd5c.0xe
0a6a86  bset 0xfdfe.0x1
0a6a88  jnb 0xfd5c.0xe,0x0a6a90
0a6a8c  bset 0xfd94.0x7
0a6a8e  bclr 0xfdfe.0xb
0a6a90  LAB_0a6a90: rets
*/
