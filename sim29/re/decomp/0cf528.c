// lam_o2_up_resp_kl15_init @ 0cf528  (60 bytes)

/* KL15 init (0ddb62): clears 0xFD5E.9..12, resets DTCs 0x77/0x78 via 0ae63c, zeros 0xCF9A..CD (52
   B), sets 0xCF9A.3 */

void lam_o2_up_resp_kl15_init(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = v_obd_lam_psp_flags;
  v_obd_lam_psp_flags = uVar2 & 0xfdff;
  uVar2 = v_obd_lam_psp_flags;
  v_obd_lam_psp_flags = uVar2 & 0xfbff;
  obd_fault_status_clr(0x78);
  uVar2 = v_obd_lam_psp_flags;
  v_obd_lam_psp_flags = uVar2 & 0xf7ff;
  obd_fault_status_clr(0x77);
  uVar2 = v_obd_lam_psp_flags;
  v_obd_lam_psp_flags = uVar2 & 0xefff;
  uVar2 = 0xcf9a;
  bVar1 = 0;
  do {
    *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) = 0;
    uVar2 = uVar2 + 1;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 0x34);
  uVar2 = DAT_00cf9a;
  DAT_00cf9a = uVar2 | 8;
  return;
}


/* ---- disassembly ----
0cf528  mov [-r0],r9
0cf52a  mov [-r0],r6
0cf52c  bclr 0xfd5e.0x9
0cf52e  bclr 0xfd5e.0xa
0cf530  mov r12,#0x78
0cf534  calls 0x0ae63c
0cf538  bclr 0xfd5e.0xb
0cf53a  mov r12,#0x77
0cf53e  calls 0x0ae63c
0cf542  bclr 0xfd5e.0xc
0cf544  mov r9,#0xcf9a
0cf548  movb RL6,#0x0
0cf54a  LAB_0cf54a: movb RL4,#0x0
0cf54c  movb [r9],RL4
0cf54e  add r9,#0x1
0cf550  addb RL6,#0x1
0cf552  cmpb RL6,#0x34
0cf556  jmpr cc_C,0x0cf54a
0cf558  mov r4,#0x8
0cf55a  or 0xcf9a,r4
0cf55e  mov r6,[r0+]
0cf560  mov r9,[r0+]
0cf562  rets
*/
