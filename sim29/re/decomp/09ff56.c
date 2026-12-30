// obd_inh_ubatt_diag @ 09ff56  (42 bytes)

/* Inhibit helper (obd_ubatt_diag 0dacec): sets 0xFD22.1 if 0xFD18.14, main-relay fault 0xFD20.0/.1,
   0xE069!=0, or DTC 0x21 (0x92466) active */

void obd_inh_ubatt_diag(void)

{
  char cVar1;
  ushort uVar2;
  
  uVar2 = v_mon_flags_fd18;
  if (((((uVar2 & 0x4000) == 0) && (uVar2 = DAT_00fd20, (uVar2 & 1) == 0)) &&
      (uVar2 = DAT_00fd20, (uVar2 & 2) == 0)) &&
     ((cVar1 = v_main_rly_odrv_st, cVar1 == '\0' &&
      ((*(ushort *)((uint3)((ushort)PTR_DAT_092466 & 0x3fff) + 0xf0000) & 0xf) == 0)))) {
    uVar2 = v_mon_flags_fd22;
    v_mon_flags_fd22 = uVar2 & 0xfffd;
    return;
  }
  uVar2 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar2 | 2;
  return;
}


/* ---- disassembly ----
09ff56  jb 0xfd18.0xe,0x09ff78
09ff5a  jb 0xfd20.0x0,0x09ff78
09ff5e  jb 0xfd20.0x1,0x09ff78
09ff62  movb RL4,0xe069
09ff66  cmpb RL4,#0x0
09ff68  jmpr cc_NE,0x09ff78
09ff6a  mov r4,0x6466
09ff6e  mov r5,[r4]
09ff70  and r5,#0xf
09ff74  cmp r5,#0x0
09ff76  jmpr cc_EQ,0x09ff7c
09ff78  LAB_09ff78: bset 0xfd22.0x1
09ff7a  rets
09ff7c  LAB_09ff7c: bclr 0xfd22.0x1
09ff7e  rets
*/
