// FUN_09099c @ 09099c  (56 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x0909a4) */
/* WARNING: Removing unreachable block (ram,0x0909b6) */
/* WARNING: Removing unreachable block (ram,0x0909b8) */
/* WARNING: Removing unreachable block (ram,0x0909d6) */
/* WARNING: Removing unreachable block (ram,0x0909d8) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_09099c(void)

{
                    /* air density factor IAT x baro (128 = 1.0, 64..169) */
  v_cyl_cut_flags = v_cyl_cut_flags | 0x8000;
  DAT_00fd00 = DAT_00fd00 | 2;
                    /* loss-torque negative bound rpm x load (12..22 mon units = x64 main) */
  ram0x07001f = T0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* ---- disassembly ----
09099c  add r0,r0
09099e  m_mon_density: bset 0xfd4c.0xf
0909a0  bset 0xfd00.0x1
0909a2  jmpr cc_NC,0x090a18
0909a4  rol r0,#0x0
0909a6  mov [r10+#0x1c],r3
0909aa  m_mon_tq_floor: shl r9,#0x2
0909ac  bset 0xfd00.0x1
0909ae  mov r2,r5
0909b0  bset 0xfd00.0x1
0909b2  movb 0x1f,0xfe4a
0909b6  m_mon_ign_corr_cool: jmpi cc_EQ,[r8]
0909b8  bset 0xfd00.0x1
0909ba  pop 0xfe4a
0909bc  bset 0xfd00.0x1
0909be  m_mon_ign_ref: rol r8,#0x2
0909c0  bset 0xfd00.0x1
0909c2  cmpb 0xfe4c,0x1f
0909c6  shl r2,r6
0909c8  bset 0xfd00.0x1
0909ca  m_mon_idle_target_max: pcall 0xfe50,0x09001f
090a18  LAB_090a18: bset 0xfd00.0x1
090a1a  m_mon_loss_bound: mov 0x1f,0xfe50
*/
