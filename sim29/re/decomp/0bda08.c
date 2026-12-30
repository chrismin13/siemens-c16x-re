// obd_mode04_clear_dtcs @ 0bda08  (46 bytes)

/* OBD-II Mode $04: checks engine stopped (0xFD30.8, rpm==0, 0c000c) then clears DTCs (0af982) &
   calls 0c0004, else NRC 0x22 */

undefined1 obd_mode04_clear_dtcs(void)

{
  ushort uVar1;
  char cVar2;
  undefined1 uVar3;
  
  uVar1 = v_eng_state_flags;
  if ((((uVar1 & 0x100) != 0) && (cVar2 = v_rpm_u8, cVar2 == '\0')) &&
     (cVar2 = obd_mode04_cond_chk(), cVar2 != '\0')) {
    uVar3 = obd_dtc_clear_svc(1);
    DAT_00e1b1 = uVar3;
    obd_mode04_post_clear();
    uVar3 = DAT_00e1b1;
    return uVar3;
  }
  return 0x22;
}


/* ---- disassembly ----
0bda08  jnb 0xfd30.0x8,0x0bda30
0bda0c  movb RL4,0xe2c0
0bda10  cmpb RL4,#0x0
0bda12  jmpr cc_NE,0x0bda30
0bda14  calls 0x0c000c
0bda18  cmpb RL4,#0x0
0bda1a  jmpr cc_EQ,0x0bda30
0bda1c  mov r12,#0x1
0bda1e  calls 0x0af982
0bda22  movb 0xe1b1,RL4
0bda26  calls 0x0c0004
0bda2a  movb RL4,0xe1b1
0bda2e  rets
0bda30  LAB_0bda30: movb RL4,#0x22
0bda34  rets
*/
