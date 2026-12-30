// kwp_rid_fc_hist_clear @ 0a27d4  (50 bytes)

/* KWP $31 RID 0xFC start handler (table 0x9131C[2]): calls diag_hist_manual_reset(0) (09f2f4) to
   clear 4-slot flight-recorder history at idle */

void kwp_rid_fc_hist_clear(void)

{
  short sVar1;
  ushort uVar2;
  char cVar3;
  
  cVar3 = diag_hist_manual_reset(0);
  if (cVar3 == '\x01') {
    v_kwp_tx_buf = 0x71;
    sVar1 = v_kwp_buf_ptr;
    DAT_00c171 = *(undefined1 *)((uint3)(sVar1 + 1U & 0x3fff) + 0xf0000);
    uVar2 = v_kwp_flags;
    v_kwp_flags = uVar2 | 0x20;
  }
  else {
    v_kwp_nrc = 0x22;
  }
  return;
}


/* ---- disassembly ----
0a27d4  mov [-r0],r6
0a27d6  mov r12,#0x0
0a27d8  calls 0x09f2f4
0a27dc  movb RL6,RL4
0a27de  cmpb RL6,#0x1
0a27e0  jmpr cc_NE,0x0a27fa
0a27e2  movb RL4,#0x71
0a27e6  movb 0xc170,RL4
0a27ea  mov r4,0xc0f6
0a27ee  movb RL5,[r4+#0x1]
0a27f2  movb 0xc171,RL5
0a27f6  bset 0xfd06.0x5
0a27f8  jmpr cc_UC,0x0a2802
0a27fa  LAB_0a27fa: movb RL4,#0x22
0a27fe  movb 0xc061,RL4
0a2802  LAB_0a2802: mov r6,[r0+]
0a2804  rets
*/
