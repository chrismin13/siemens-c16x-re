// kwp_flash_entry_tmr10_cb @ 0a214e  (98 bytes)

/* 10 ms soft-timer 10 callback (0xF7E6): waits for engine stopped & v_wdm_flash_st==2
   (sys_wdm_flash_entry 0e775c), then enters bootloader via 0a26a6 (else NRC 0x22) */

void kwp_flash_entry_tmr10_cb(void)

{
  short sVar1;
  ushort uVar2;
  undefined1 uVar3;
  char cVar4;
  
  cVar4 = v_rpm_u8;
  if ((cVar4 == '\0') && (uVar2 = v_eng_state_flags, (uVar2 & 0x100) != 0)) {
    sys_wdm_flash_entry();
    sVar1 = v_wdm_flash_st;
    if (sVar1 == 2) {
      kwp_bootloader_jump();
      return;
    }
    DAT_00f7d0 = 1;
    v_isotp_state = 3;
    v_kwp_nrc = 0x22;
    uVar2 = v_kwp_buf_ptr;
    uVar3 = DAT_00c128;
    *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) = uVar3;
    kwp_resp_send();
    return;
  }
  DAT_00f7d0 = 1;
  v_isotp_state = 3;
  uVar2 = v_kwp_buf_ptr;
  uVar3 = DAT_00c128;
  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) = uVar3;
  v_kwp_nrc = 0x22;
  kwp_resp_send();
  return;
}


/* ---- disassembly ----
0a214e  movb RL4,0xe2c0
0a2152  cmpb RL4,#0x0
0a2154  jmpr cc_NE,0x0a218e
0a2156  jnb 0xfd30.0x8,0x0a218e
0a215a  calls 0x0e775c
0a215e  mov r4,0xc0ba
0a2162  cmp r4,#0x2
0a2164  jmpr cc_NE,0x0a216c
0a2166  calls 0x0a26a6
0a216a  rets
0a216c  LAB_0a216c: mov r4,#0x1
0a216e  mov 0xf7d0,r4
0a2172  mov r5,#0x3
0a2174  mov 0xc102,r5
0a2178  movb RL4,#0x22
0a217c  movb 0xc061,RL4
0a2180  mov r4,0xc0f6
0a2184  movb [r4],0xc128
0a2188  calls 0x0a2b54
0a218c  rets
0a218e  LAB_0a218e: mov r4,#0x1
0a2190  mov 0xf7d0,r4
0a2194  mov r5,#0x3
0a2196  mov 0xc102,r5
0a219a  mov r2,0xc0f6
0a219e  movb [r2],0xc128
0a21a2  movb RL4,#0x22
0a21a6  movb 0xc061,RL4
0a21aa  calls 0x0a2b54
0a21ae  rets
*/
