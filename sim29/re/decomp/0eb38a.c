// io_isr_adc_inject @ 0eb38a  (100 bytes)

/* vec 0x29 ADEIC (bank 0xFBD8): priority-queued ADC injected conversion ISR; 0xF924 via 0x90B1E
   (ch0 knock -> 0xF908, ch13 -> 0xF90A); S75 09ddfa */

void io_isr_adc_inject(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  undefined1 *puVar4;
  
  uVar1 = DAT_00fda4;
  if ((uVar1 & 0x400) != 0) {
    uVar1 = DAT_00fda4;
    if ((uVar1 & 0x200) != 0) {
      __atomic(2);
      ADCON = 0x2af;
      uVar3 = T1;
      v_adc_scan_t1 = uVar3;
      uVar1 = DAT_00fda4;
      DAT_00fda4 = uVar1 & 0xfdff;
    }
    sVar2 = DAT_00f92a;
    uVar1 = ADDAT2;
    **(ushort **)(sVar2 + 2) = uVar1 & 0x3ff;
    uVar1 = ADCON;
    ADCON = uVar1 & 0xfbff;
    uVar1 = DAT_00fda4;
    DAT_00fda4 = uVar1 & 0xfbff;
  }
  __atomic(3);
  sVar2 = v_adc_inj_req;
  if (sVar2 == 0) {
    uVar1 = DAT_00fda4;
    DAT_00fda4 = uVar1 & 0xff7f;
  }
  else {
    uVar1 = DAT_00fda4;
    DAT_00fda4 = uVar1 | 0x400;
    puVar4 = (undefined1 *)0x0;
    if (sVar2 != 0) {
      puVar4 = (undefined1 *)LZCOUNT(sVar2);
    }
    uVar1 = v_adc_inj_req;
    v_adc_inj_req = uVar1 & (0x7fffU >> (short)puVar4 | 0x7fff << 0x10 - (short)puVar4);
    DAT_00f92a = (undefined2 *)((short)puVar4 * 4 + 0x4b1e);
    ADDAT2 = *(undefined2 *)((short)puVar4 * 4 + 0x4b1e);
    uVar1 = ADCON;
    ADCON = uVar1 & 0xf7ff;
    uVar1 = ADCON;
    ADCON = uVar1 | 0x400;
    uVar1 = ADCON;
    ADCON = uVar1 | 0x800;
  }
  return;
}


/* ---- disassembly ----
0eb38a  scxt 0xfe10,#0xfbd8
0eb38e  jnb 0xfda4.0xa,0x0eb3b8
0eb392  jnb 0xfda4.0x9,0x0eb3a2
0eb396  atomic #0x2
0eb398  mov 0xffa0,#0x2af
0eb39c  mov 0xf926,0xfe52
0eb3a0  bclr 0xfda4.0x9
0eb3a2  LAB_0eb3a2: mov r0,0xf92a
0eb3a6  mov r0,[r0+#0x2]
0eb3aa  mov r1,0xf0a0
0eb3ae  and r1,#0x3ff
0eb3b2  mov [r0],r1
0eb3b4  bclr 0xffa0.0xa
0eb3b6  bclr 0xfda4.0xa
0eb3b8  LAB_0eb3b8: atomic #0x3
0eb3ba  mov r1,0xf924
0eb3be  jmpr cc_EQ,0x0eb3e8
0eb3c0  bset 0xfda4.0xa
0eb3c2  prior r0,r1
0eb3c4  mov r1,#0x7fff
0eb3c8  ror r1,r0
0eb3ca  and 0xf924,r1
0eb3ce  shl r0,#0x2
0eb3d0  add r0,#0x4b1e
0eb3d4  mov 0xf92a,r0
0eb3d8  mov r0,[r0+#0x0]
0eb3dc  mov 0xf0a0,r0
0eb3e0  bclr 0xffa0.0xb
0eb3e2  bset 0xffa0.0xa
0eb3e4  bset 0xffa0.0xb
0eb3e6  jmpr cc_UC,0x0eb3ea
0eb3e8  LAB_0eb3e8: bclr 0xfda4.0x7
0eb3ea  LAB_0eb3ea: pop 0xfe10
0eb3ec  reti
*/
