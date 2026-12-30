// ccp_cal_page_get @ 0a7a02  (26 bytes)

/* Queries active calibration page: returns 0x00070000 if ADDRSEL2==0x504 (RAM working page), else
   0x000F0000 (Flash reference page) */

int ccp_cal_page_get(void)

{
  short sVar1;
  ushort uVar2;
  
  sVar1 = ADDRSEL2;
  if (sVar1 == 0x504) {
    uVar2 = 7;
  }
  else {
    uVar2 = 0xf;
  }
  return (uint)uVar2 << 0x10;
}


/* ---- disassembly ----
0a7a02  mov r4,0xfe1a
0a7a06  cmp r4,#0x504
0a7a0a  jmpr cc_NE,0x0a7a12
0a7a0c  mov r12,#0x0
0a7a0e  mov r13,#0x7
0a7a10  jmpr cc_UC,0x0a7a16
0a7a12  LAB_0a7a12: mov r12,#0x0
0a7a14  mov r13,#0xf
0a7a16  LAB_0a7a16: mov r4,r12
0a7a18  mov r5,r13
0a7a1a  rets
*/
