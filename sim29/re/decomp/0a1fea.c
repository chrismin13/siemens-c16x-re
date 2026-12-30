// kwp_svc_85_dtc_setting @ 0a1fea  (88 bytes)

/* KWP2000 $85 ControlDTCSetting handler (0x91866[19]): toggles DTC logging on/off via 0afa4c and
   returns $C5 */

void kwp_svc_85_dtc_setting(void)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  
  sVar2 = v_kwp_buf_ptr;
  cVar1 = *(char *)((uint3)(sVar2 + 1U & 0x3fff) + 0xf0000);
  if (cVar1 == '\x01') {
    obd_dtc_freeze_or_clr(0);
  }
  else if (cVar1 == '\x02') {
    obd_dtc_freeze_or_clr(1);
  }
  else {
    v_kwp_nrc = 0x12;
  }
  cVar1 = v_kwp_nrc;
  if (cVar1 != '\x12') {
    sVar2 = v_kwp_buf_ptr;
    DAT_00e073 = *(undefined1 *)((uint3)(sVar2 + 1U & 0x3fff) + 0xf0000);
    uVar3 = v_kwp_flags;
    v_kwp_flags = uVar3 | 0x20;
    v_kwp_tx_buf = 0xc5;
    DAT_00c171 = *(undefined1 *)((uint3)(sVar2 + 1U & 0x3fff) + 0xf0000);
    v_kwp_tx_len = 2;
  }
  return;
}


/* ---- disassembly ----
0a1fea  mov [-r0],r6
0a1fec  mov r4,0xc0f6
0a1ff0  movb RL5,[r4+#0x1]
0a1ff4  cmpb RL5,#0x1
0a1ff6  jmpr cc_EQ,0x0a1ffe
0a1ff8  cmpb RL5,#0x2
0a1ffa  jmpr cc_EQ,0x0a2006
0a1ffc  jmpr cc_UC,0x0a200e
0a1ffe  LAB_0a1ffe: mov r12,#0x0
0a2000  calls 0x0afa4c
0a2004  jmpr cc_UC,0x0a2016
0a2006  LAB_0a2006: mov r12,#0x1
0a2008  calls 0x0afa4c
0a200c  jmpr cc_UC,0x0a2016
0a200e  LAB_0a200e: movb RL4,#0x12
0a2012  movb 0xc061,RL4
0a2016  LAB_0a2016: movb RL4,0xc061
0a201a  cmpb RL4,#0x12
0a201e  jmpr cc_EQ,0x0a203e
0a2020  mov r6,0xc0f6
0a2024  add r6,#0x1
0a2026  movb 0xe073,[r6]
0a202a  bset 0xfd06.0x5
0a202c  movb RL5,#0xc5
0a2030  movb 0xc170,RL5
0a2034  movb 0xc171,[r6]
0a2038  mov r4,#0x2
0a203a  mov 0xc10e,r4
0a203e  LAB_0a203e: mov r6,[r0+]
0a2040  rets
*/
