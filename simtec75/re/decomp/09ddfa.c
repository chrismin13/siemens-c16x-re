// io_adc_inject_isr @ 09ddfa  (94 bytes)

/* ISR ADC channel injection (vector 0x29): serves queued injected conversions (request bits 0xF9CC,
   channel table 0x935B0, result to 0xF9A2+2n), restarts the 1 ms auto-scan; used by the knock
   window (bit 15) */

void io_adc_inject_isr(void)

{
  undefined1 *puVar1;
  
  if ((v_sys_flags2 & 1) != 0) {
    if ((v_sys_flags & 0x8000) != 0) {
      ADCON = 0x2af;
      v_sys_flags = v_sys_flags & 0x7fff;
    }
    *v_adc_inj_dst = (ushort)ADDAT2 & 0x3ff;
    ADCON = ADCON & 0xfbff;
    v_sys_flags2 = v_sys_flags2 & 0xfffe;
  }
  __atomic(3);
  if (v_adc_inj_req == 0) {
    v_sys_flags = v_sys_flags & 0xbfff;
  }
  else {
    v_sys_flags2 = v_sys_flags2 | 1;
    puVar1 = (undefined1 *)0x0;
    if (v_adc_inj_req != 0) {
      puVar1 = (undefined1 *)LZCOUNT(v_adc_inj_req);
    }
    v_adc_inj_req = v_adc_inj_req & (0x7fffU >> (short)puVar1 | 0x7fff << 0x10 - (short)puVar1);
    v_adc_inj_dst = (ushort *)((short)puVar1 * 2 + -0x65e);
    ADDAT2 = *(undefined1 **)((short)puVar1 * 2 + -0x4a50);
    ADCON = ADCON & 0xf7ff | 0xc00;
  }
  return;
}


/* ---- disassembly ----
09ddfa  scxt 0xfe10,#0xf2dc
09ddfe  jnb 0xfd98.0x0,0x09de1e
09de02  jnb 0xfd96.0xf,0x09de0c
09de06  mov 0xffa0,#0x2af
09de0a  bclr 0xfd96.0xf
09de0c  LAB_09de0c: mov r1,0xf0a0
09de10  and r1,#0x3ff
09de14  mov r0,0xf9ce
09de18  mov [r0],r1
09de1a  bclr 0xffa0.0xa
09de1c  bclr 0xfd98.0x0
09de1e  LAB_09de1e: atomic #0x3
09de20  mov r1,0xf9cc
09de24  jmpr cc_EQ,0x09de52
09de26  bset 0xfd98.0x0
09de28  prior r0,r1
09de2a  mov r1,#0x7fff
09de2e  ror r1,r0
09de30  and 0xf9cc,r1
09de34  shl r0,#0x1
09de36  mov r1,r0
09de38  add r1,#0xf9a2
09de3c  mov 0xf9ce,r1
09de40  add r0,#0xb5b0
09de44  mov r0,[r0]
09de46  mov 0xf0a0,r0
09de4a  bclr 0xffa0.0xb
09de4c  bset 0xffa0.0xa
09de4e  bset 0xffa0.0xb
09de50  jmpr cc_UC,0x09de54
09de52  LAB_09de52: bclr 0xfd96.0xe
09de54  LAB_09de54: pop 0xfe10
09de56  reti
*/
