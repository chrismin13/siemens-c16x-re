// crk_rpm_reset @ 0c7be6  (52 bytes)

/* zeros v_rpm, v_rpm32, v_rpm_grad, 0xCADC, and sets segment period buffers 0xE15C..E168 to 0xFFFF
    */

void crk_rpm_reset(void)

{
  bool bVar1;
  short sVar2;
  
  v_rpm32 = 0;
  v_rpm = 0;
  sVar2 = 0;
  do {
    *(undefined2 *)((int3)&v_seg_time_ring + (uint3)(ushort)(sVar2 << 1)) = 0xffff;
    bVar1 = sVar2 < 3;
    sVar2 = sVar2 + 1;
  } while (bVar1);
  v_seg_dt_4us = 0xffff;
  DAT_00e168 = 0xffff;
  DAT_00e166 = 0xffff;
  v_rpm_grad_prev = 0;
  v_rpm_grad = 0;
  return;
}


/* ---- disassembly ----
0c7be6  movb 0xcada,0xff1c
0c7bea  mov 0xe15a,0xff1c
0c7bee  mov r12,#0x0
0c7bf0  LAB_0c7bf0: mov r13,0xff1e
0c7bf4  mov r14,r12
0c7bf6  shl r14,#0x1
0c7bf8  mov [r14+#0xe15e],r13
0c7bfc  cmpi1 r12,#0x3
0c7bfe  jmpr cc_SLT,0x0c7bf0
0c7c00  mov 0xe15c,0xff1e
0c7c04  mov 0xe168,0xff1e
0c7c08  mov r12,0xe168
0c7c0c  mov 0xe166,r12
0c7c10  movb 0xcadc,0xff1c
0c7c14  movb 0xcadb,0xff1c
0c7c18  rets
*/
