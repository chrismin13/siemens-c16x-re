// obd_o2_release_front @ 0b4d16  (46 bytes)

/* clears 0xFD40.0 after non-FC air mass 0xD6DC >= cal 0x70622 (27000); kept during FC while 0xD6DA
   < 0x70624 (1800) (verified) */

void obd_o2_release_front(void)

{
  if (((v_pwr_flags & 0x800) != 0) && (v_rpm32 != '\0')) {
    if ((v_eng_flags & 0x20) == 0) {
      if (c_o2_rel_front_air <= v_air_mass_int_b) {
        v_drv_flags = v_drv_flags & 0xfffe;
        return;
      }
    }
    else if (v_air_mass_int_a < c_o2_rel_front_fc) {
      return;
    }
  }
  v_drv_flags = v_drv_flags | 1;
  return;
}


/* ---- disassembly ----
0b4d16  jnb 0xfd8a.0xb,0x0b4d40
0b4d1a  movb RL1,0xcada
0b4d1e  cmpb RL1,#0x0
0b4d20  jmpr cc_ULE,0x0b4d40
0b4d22  jnb 0xfdbe.0x5,0x0b4d32
0b4d26  mov r12,0xd6da
0b4d2a  cmp r12,0x624
0b4d2e  jmpr cc_C,0x0b4d42
0b4d30  jmpr cc_UC,0x0b4d40
0b4d32  LAB_0b4d32: mov r12,0xd6dc
0b4d36  cmp r12,0x622
0b4d3a  jmpr cc_C,0x0b4d40
0b4d3c  bclr 0xfd40.0x0
0b4d3e  rets
0b4d40  LAB_0b4d40: bset 0xfd40.0x0
0b4d42  LAB_0b4d42: rets
*/
