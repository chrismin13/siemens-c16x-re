// io_adc_seg_avg_calc @ 0e6a5a  (88 bytes)

/* Computes per-segment mean of linearised ADC ch3 (MAF) from active ping-pong accumulator
   (0xF76C/0xF774 or 0xF770/0xF776, toggled by 0xFD92.11) into 0xF764 and clears sum/count */

void io_adc_seg_avg_calc(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  
  uVar4 = DAT_00fd92;
  if ((uVar4 & 0x800) == 0) {
    sVar3 = DAT_00f776;
    if (sVar3 != 0) {
      uVar2 = DAT_00f772;
      uVar1 = DAT_00f770;
      DAT_00f764 = (short)(CONCAT22(uVar2,uVar1) / (uint)(ushort)(sVar3 << 1));
      DAT_00f770 = 0;
      DAT_00f772 = 0;
      DAT_00f776 = 0;
    }
  }
  else {
    sVar3 = DAT_00f774;
    if (sVar3 != 0) {
      uVar2 = DAT_00f76e;
      uVar1 = v_maf_seg_sum_a;
      DAT_00f764 = (short)(CONCAT22(uVar2,uVar1) / (uint)(ushort)(sVar3 << 1));
      v_maf_seg_sum_a = 0;
      DAT_00f76e = 0;
      DAT_00f774 = 0;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0e6a5a  jnb 0xfd92.0xb,0x0e6a88
0e6a5e  mov r4,0xf774
0e6a62  cmp r4,#0x0
0e6a64  jmpr cc_EQ,0x0e6ab0
0e6a66  shl r4,#0x1
0e6a68  mov 0xfe0c,0xf76e
0e6a6c  mov 0xfe0e,0xf76c
0e6a70  divlu r4
0e6a72  mov r4,0xfe0e
0e6a76  mov 0xf764,r4
0e6a7a  mov 0xf76c,0xff1c
0e6a7e  mov 0xf76e,0xff1c
0e6a82  mov 0xf774,0xff1c
0e6a86  rets
0e6a88  LAB_0e6a88: mov r4,0xf776
0e6a8c  cmp r4,#0x0
0e6a8e  jmpr cc_EQ,0x0e6ab0
0e6a90  shl r4,#0x1
0e6a92  mov 0xfe0c,0xf772
0e6a96  mov 0xfe0e,0xf770
0e6a9a  divlu r4
0e6a9c  mov r4,0xfe0e
0e6aa0  mov 0xf764,r4
0e6aa4  mov 0xf770,0xff1c
0e6aa8  mov 0xf772,0xff1c
0e6aac  mov 0xf776,0xff1c
0e6ab0  LAB_0e6ab0: rets
*/
