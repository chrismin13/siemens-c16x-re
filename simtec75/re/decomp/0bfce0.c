// knk_diag_dispatch @ 0bfce0  (92 bytes)

/* gate knock diagnostics (load, rpm, not FC/overrun/crk fault) -> noise/sensor/retard DTCs */

void knk_diag_dispatch(void)

{
  ushort uVar1;
  
  if ((((((v_knk_flags & 0x8000) == 0) || (v_air_charge_pred <= c_knk_diag_min_load)) ||
       (v_rpm32 <= c_knk_diag_min_rpm32)) ||
      (((v_eng_flags & 0x20) != 0 || ((v_eng_flags & 0x10) != 0)))) ||
     (((v_mon_status & 0x4000) != 0 || (((v_crk_flags2 & 4) != 0 || ((v_crk_flags2 & 8) != 0)))))) {
    v_knk_flags = v_knk_flags & 0xbfff | 0x800;
  }
  else {
    v_knk_flags = v_knk_flags | 0x4000;
  }
  if ((v_knk_flags & 0x4000) != 0) {
    uVar1 = 1 << (ushort)v_knk_cyl_slot & 10;
    if (uVar1 != 0) {
      knk_sensor_diff_check(0,uVar1);
    }
    knk_noise_range_check(0);
    knk_max_retard_diag();
    knk_sensor_fault_rep();
  }
  return;
}


/* ---- disassembly ----
0bfce0  jnb 0xfdae.0xf,0x0bfd10
0bfce4  mov r12,0xd6de
0bfce8  cmp r12,0x63c
0bfcec  jmpr cc_ULE,0x0bfd10
0bfcee  movb RL1,0xcada
0bfcf2  cmpb RL1,0x28a
0bfcf6  jmpr cc_ULE,0x0bfd10
0bfcf8  jb 0xfdbe.0x5,0x0bfd10
0bfcfc  jb 0xfdbe.0x4,0x0bfd10
0bfd00  jb 0xfd94.0xe,0x0bfd10
0bfd04  jb 0xfd8e.0x2,0x0bfd10
0bfd08  jb 0xfd8e.0x3,0x0bfd10
0bfd0c  bset 0xfdae.0xe
0bfd0e  jmpr cc_UC,0x0bfd14
0bfd10  LAB_0bfd10: bclr 0xfdae.0xe
0bfd12  bset 0xfdae.0xb
0bfd14  LAB_0bfd14: jnb 0xfdae.0xe,0x0bfd3a
0bfd18  movbz r12,0xca5e
0bfd1c  mov r13,#0x1
0bfd1e  shl r13,r12
0bfd20  and r13,#0xa
0bfd24  jmpr cc_EQ,0x0bfd2c
0bfd26  mov r12,#0x0
0bfd28  calls 0x0bfd3c
0bfd2c  LAB_0bfd2c: mov r12,#0x0
0bfd2e  calls 0x0bfe4a
0bfd32  calls 0x0bfe6a
0bfd36  calls 0x0bfef4
0bfd3a  LAB_0bfd3a: rets
*/
