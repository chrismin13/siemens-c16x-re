// io_isr_ssc_rx @ 0ee66c  (54 bytes)

/* vec 0x2E SSCRIC (bank 0xFC0C): SPI/SSC RX dispatcher (calls active R1 RX handler; restores
   SSCTIC=0x6A/SSCRIC=0xE9 after WDM PEC transfer) */

void io_isr_ssc_rx(void)

{
  ushort uVar1;
  short sVar2;
  ushort in_r1;
  short extraout_r3;
  
  uVar1 = SSCTIC;
  if ((uVar1 & 0x3f) == 0x3d) {
    SSCTIC = 0x6a;
    SSCRIC = 0xe9;
  }
  else {
    (*(code *)((uint3)in_r1 | 0xe0000))();
    uVar1 = DAT_00fd98;
    if ((uVar1 & 0x800) == 0) {
      uVar1 = SSCTIC;
      SSCTIC = uVar1 & 0xff3f | 0xc0;
      sVar2 = v_ssc_job_flags;
      if (-1 < sVar2 << extraout_r3) {
        uVar1 = DAT_00fd98;
        DAT_00fd98 = uVar1 & 0xdfff;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0ee66c  scxt 0xfe10,#0xfc0c
0ee670  nop
0ee672  mov r4,0xff72
0ee676  and r4,#0x3f
0ee67a  cmp r4,#0x3d
0ee67e  jmpr cc_EQ,0x0ee696
0ee680  calli cc_UC,[r1]
0ee682  jb 0xfd98.0xb,0x0ee694
0ee686  bfldl 0xff72,#0xc0,#0xc0
0ee68a  mov r2,0xfdbc
0ee68e  shl r2,r3
0ee690  jmpr cc_N,0x0ee694
0ee692  bclr 0xfd98.0xd
0ee694  LAB_0ee694: jmpr cc_UC,0x0ee69e
0ee696  LAB_0ee696: mov 0xff72,#0x6a
0ee69a  mov 0xff74,#0xe9
0ee69e  LAB_0ee69e: pop 0xfe10
0ee6a0  reti
*/
