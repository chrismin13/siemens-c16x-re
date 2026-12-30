// io_isr_cc16_drv_diag @ 0ef092  (74 bytes)

/* vec 0x30 CC16IC (bank 0xFC4E): output-driver IC fault-retry state machine (tbl 0x90C72, toggles
   0xFDC4.{9,10,12,8} via SSC2 6-byte frame, event 1) */

void io_isr_cc16_drv_diag(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort unaff_CP;
  
  uVar1 = CCM4;
  CCM4 = uVar1 | 7;
  uVar1 = T2IC;
  T2IC = uVar1 | 0xc0;
  if (&stack0xfffe < (undefined1 *)0x4c92) {
    (*(code *)((uint3)unaff_CP | 0xe0000))();
  }
  else {
    uVar1 = DAT_00fd98;
    if ((uVar1 & 0x20) == 0) {
      uVar1 = DAT_00fd98;
      DAT_00fd98 = uVar1 & 0xfffd;
    }
    else {
      uVar1 = DAT_00fd98;
      DAT_00fd98 = uVar1 & 0xffef;
    }
    DAT_00f880 = 0;
    DAT_00f86a = 0;
    uVar1 = DAT_00f866;
    DAT_00f866 = uVar1 | 0xa855;
    uVar3 = v_sched_evt_ovf;
    uVar1 = v_os_event_pend;
    uVar4 = v_sched_evt_ovf;
    v_sched_evt_ovf = uVar4 & 0xfffd | uVar3 & 2 | uVar1 & 2;
    uVar2 = v_os_event_pend;
    uVar3 = v_sched_evt_en;
    uVar1 = v_os_event_pend;
    v_os_event_pend = uVar1 & 0xfffd | uVar3 & 2;
  }
  return;
}


/* ---- disassembly ----
0ef092  scxt 0xfe10,#0xfc4e
0ef096  nop
0ef098  bfldl 0xff22,#0x0,#0x7
0ef09c  extr #0x1
0ef09e  bfldl 0xff60,#0x0,#0xc0
0ef0a2  cmp r0,#0x4c92
0ef0a6  jmpr cc_C,0x0ef0d4
0ef0a8  jnb 0xfd98.0x5,0x0ef0b0
0ef0ac  bclr 0xfd98.0x4
0ef0ae  jmpr cc_UC,0x0ef0b2
0ef0b0  LAB_0ef0b0: bclr 0xfd98.0x1
0ef0b2  LAB_0ef0b2: mov r3,0xff1c
0ef0b6  mov 0xf880,r3
0ef0ba  mov 0xf86a,r3
0ef0be  mov r3,#0xa855
0ef0c2  or 0xf866,r3
0ef0c6  mov r0,#0x4c72
0ef0ca  bor 0xfd04.0x1,0xfd00.0x1
0ef0ce  bmov 0xfd00.0x1,0xfd02.0x1
0ef0d2  jmpr cc_UC,0x0ef0d8
0ef0d4  LAB_0ef0d4: mov r1,[r0]
0ef0d6  calli cc_UC,[r1]
0ef0d8  LAB_0ef0d8: pop 0xfe10
0ef0da  reti
*/
