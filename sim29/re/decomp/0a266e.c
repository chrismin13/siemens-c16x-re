// kwp_bootloader_req @ 0a266e  (56 bytes)

/* Bootloader/reset prep helper (0a29f6/0a2a02): verifies RPM==0 & idle (0xFD30.8), sends NRC 0x78
   ResponsePending, calls sys_wdm_flash_entry (0e775c), arms 40 ms timer 10 (0xF7E6=4 -> 0a214e) */

void kwp_bootloader_req(void)

{
  undefined1 uVar1;
  char cVar2;
  ushort uVar3;
  
  cVar2 = v_rpm_u8;
  if ((cVar2 == '\0') && (uVar3 = v_eng_state_flags, (uVar3 & 0x100) != 0)) {
    v_kwp_nrc = 0x78;
    kwp_resp_send();
    sys_wdm_flash_entry();
    uVar1 = v_kwp_req_sid;
    DAT_00c128 = uVar1;
    DAT_00f7e6 = 4;
    uVar3 = v_kwp_flags;
    v_kwp_flags = uVar3 | 0x800;
    return;
  }
  v_kwp_nrc = 0x22;
  return;
}


/* ---- disassembly ----
0a266e  movb RL4,0xe2c0
0a2672  cmpb RL4,#0x0
0a2674  jmpr cc_NE,0x0a269c
0a2676  jnb 0xfd30.0x8,0x0a269c
0a267a  movb RL5,#0x78
0a267e  movb 0xc061,RL5
0a2682  calls 0x0a2b54
0a2686  calls 0x0e775c
0a268a  movb RL4,0xc05d
0a268e  movb 0xc128,RL4
0a2692  mov r4,#0x4
0a2694  mov 0xf7e6,r4
0a2698  bset 0xfd06.0xb
0a269a  rets
0a269c  LAB_0a269c: movb RL4,#0x22
0a26a0  movb 0xc061,RL4
0a26a4  rets
*/
