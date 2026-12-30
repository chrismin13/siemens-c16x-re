// io_adc_inject_req @ 0e318c  (16 bytes)

/* Queue injected ADC conversion mask R12 into v_adc_inj_req (0xF924); atomically sets 0xFDA4.7 and
   triggers ADEIC.IR (0xFF9A.7) if idle */

void io_adc_inject_req(ushort param_1)

{
  ushort uVar1;
  
  uVar1 = v_adc_inj_req;
  v_adc_inj_req = uVar1 | param_1;
  __atomic(3);
  uVar1 = DAT_00fda4;
  if ((uVar1 & 0x80) == 0) {
    uVar1 = DAT_00fda4;
    DAT_00fda4 = uVar1 | 0x80;
    uVar1 = ADEIC;
    ADEIC = uVar1 | 0x80;
  }
  return;
}


/* ---- disassembly ----
0e318c  or 0xf924,r12
0e3190  atomic #0x3
0e3192  jb 0xfda4.0x7,0x0e319a
0e3196  bset 0xfda4.0x7
0e3198  bset 0xff9a.0x7
0e319a  LAB_0e319a: rets
*/
