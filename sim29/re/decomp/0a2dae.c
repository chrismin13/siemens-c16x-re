// kwp_did_1125_eng_state @ 0a2dae  (28 bytes)

/* KWP $22 DID 0x1125 getter (table 0x91444[60]): returns 0xFF if 0xFD2C.13 set, 1 if 0xFD30.14
   (decel/WOT/load flag), else 0 */

undefined1 kwp_did_1125_eng_state(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  uVar1 = v_mon_flags_fd2c;
  if ((uVar1 & 0x2000) == 0) {
    uVar1 = v_eng_state_flags;
    if ((uVar1 & 0x4000) == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 0xff;
  }
  return uVar2;
}


/* ---- disassembly ----
0a2dae  mov [-r0],r6
0a2db0  jnb 0xfd2c.0xd,0x0a2dba
0a2db4  movb RL6,#0xff
0a2db8  jmpr cc_UC,0x0a2dc4
0a2dba  LAB_0a2dba: jb 0xfd30.0xe,0x0a2dc2
0a2dbe  movb RL6,#0x0
0a2dc0  jmpr cc_UC,0x0a2dc4
0a2dc2  LAB_0a2dc2: movb RL6,#0x1
0a2dc4  LAB_0a2dc4: movb RL4,RL6
0a2dc6  mov r6,[r0+]
0a2dc8  rets
*/
