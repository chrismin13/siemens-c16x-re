// obd_o2_release_rear @ 0b4d50  (46 bytes)

/* clears 0xFD40.3 after non-FC air mass 0xD6DC >= cal 0x7061E (27000); kept during FC while 0xD6DA
   < 0x70620 (2880) (verified) */

void obd_o2_release_rear(void)

{
  if (((v_pwr_flags & 0x800) != 0) && (v_rpm32 != '\0')) {
    if ((v_eng_flags & 0x20) == 0) {
      if (c_o2_rel_rear_air <= v_air_mass_int_b) {
        v_drv_flags = v_drv_flags & 0xfff7;
        return;
      }
    }
    else if (v_air_mass_int_a < c_o2_rel_rear_fc) {
      return;
    }
  }
  v_drv_flags = v_drv_flags | 8;
  return;
}


/* ---- disassembly ----
0b4d50  jnb 0xfd8a.0xb,0x0b4d7a
0b4d54  movb RL1,0xcada
0b4d58  cmpb RL1,#0x0
0b4d5a  jmpr cc_ULE,0x0b4d7a
0b4d5c  jnb 0xfdbe.0x5,0x0b4d6c
0b4d60  mov r12,0xd6da
0b4d64  cmp r12,0x620
0b4d68  jmpr cc_C,0x0b4d7c
0b4d6a  jmpr cc_UC,0x0b4d7a
0b4d6c  LAB_0b4d6c: mov r12,0xd6dc
0b4d70  cmp r12,0x61e
0b4d74  jmpr cc_C,0x0b4d7a
0b4d76  bclr 0xfd40.0x3
0b4d78  rets
0b4d7a  LAB_0b4d7a: bset 0xfd40.0x3
0b4d7c  LAB_0b4d7c: rets
*/
