// kwp_did_0003_fuel_sys @ 0a2eda  (18 bytes)

/* KWP $22 DID 0x0003 getter (table 0x91444[104]): returns OBD-II Fuel System Status (0xE248 & 0x1F)
    */

byte kwp_did_0003_fuel_sys(void)

{
  byte bVar1;
  
  bVar1 = v_obd_fuel_sys_stat;
  return bVar1 & 0x1f;
}


/* ---- disassembly ----
0a2eda  mov [-r0],r6
0a2edc  movb RL6,0xe248
0a2ee0  movbz r12,RL6
0a2ee2  and r12,#0x1f
0a2ee6  mov r4,r12
0a2ee8  mov r6,[r0+]
0a2eea  rets
*/
