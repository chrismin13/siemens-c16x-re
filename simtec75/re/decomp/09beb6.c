// can2_err_indication @ 09beb6  (74 bytes)

/* CAN2 error interrupt handler: reports "bus off" (code 3) or "wake" (code 0) to the CAN2 network
   manager by a request 0x11, otherwise only counts it (0xCC56 down) */

undefined1 can2_err_indication(short param_1)

{
  ushort uVar1;
  
  DAT_00fbac = 0x11;
  CC11IC = CC11IC & 0xffbf;
  uVar1 = param_1 + 2;
  if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 4) == 0) {
    if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 8) == 0) {
      DAT_00cc56 = DAT_00cc56 + '\x01';
    }
    else {
      DAT_00fbae = 0;
      *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xf7;
    }
  }
  else {
    DAT_00fbae = 3;
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xfb;
  }
  CC11IC = CC11IC | 0x40;
  can2_il_request(0xfbac);
  return 0;
}


/* ---- disassembly ----
09beb6  movb RL1,#0x11
09beba  movb 0xfbac,RL1
09bebe  extr #0x1
09bec0  bclr 0xff8e.0x6
09bec2  mov r13,r12
09bec4  add r13,#0x2
09bec6  movb RL2,[r13]
09bec8  jnb r2.0x2,0x09beda
09becc  movb RL2,#0x3
09bece  movb 0xfbae,RL2
09bed2  movb RL3,[r13]
09bed4  bclr r3.0x2
09bed6  movb [r13],RL3
09bed8  jmpr cc_UC,0x09bef0
09beda  LAB_09beda: movb RL1,[r13]
09bedc  jnb r1.0x3,0x09beec
09bee0  movb 0xfbae,0xff1c
09bee4  movb RL1,[r13]
09bee6  bclr r1.0x3
09bee8  movb [r13],RL1
09beea  jmpr cc_UC,0x09bef0
09beec  LAB_09beec: subb 0xcc56,0xff1e
09bef0  LAB_09bef0: extr #0x1
09bef2  bset 0xff8e.0x6
09bef4  mov r12,#0xfbac
09bef8  calls 0x09b774
09befc  movb RL4,#0x0
09befe  rets
*/
