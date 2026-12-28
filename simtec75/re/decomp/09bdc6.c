// can2_tx_confirmation @ 09bdc6  (78 bytes)

/* CAN2 frame was sent: takes the object from list 0xF7D8 and tells the message layer (code 0x10),
   which runs the sent callback, for example ccp_dto_tx_conf (09bdc6). Runs for interrupt note bit 0
   = sent, set by can2_isr 0a2176. CORRECTS: this and 09be14 had their names swapped */

undefined1 can2_tx_confirmation(short param_1)

{
  byte bVar1;
  
  DAT_00fb9e = 0x10;
  bVar1 = can2_pend_pop(param_1 + 4);
  DAT_00fba0 = *(undefined2 *)((uint3)bVar1 * 2 + 0xfbb4);
  DAT_00fba2 = 3;
  can2_drv_api(0xfb9e);
  CC11IC = CC11IC & 0xffbf;
  if (*(short *)((uint3)(param_1 + 4U & 0x3fff) + 0x70000) == 0) {
    *(byte *)((uint3)(param_1 + 2U & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(param_1 + 2U & 0x3fff) + 0x70000) & 0xfe;
  }
  CC11IC = CC11IC | 0x40;
  return 0;
}


/* ---- disassembly ----
09bdc6  mov [-r0],r8
09bdc8  mov [-r0],r6
09bdca  mov r8,r12
09bdcc  movb RL1,#0x10
09bdd0  movb 0xfb9e,RL1
09bdd4  mov r12,r8
09bdd6  add r12,#0x4
09bdd8  calls 0x09bda2
09bddc  movbz r6,RL4
09bdde  shl r6,#0x1
09bde0  mov r12,[r6+#0xfbb4]
09bde4  mov 0xfba0,r12
09bde8  movb RL6,#0x3
09bdea  movb 0xfba2,RL6
09bdee  mov r12,#0xfb9e
09bdf2  calls 0x09b834
09bdf6  extr #0x1
09bdf8  bclr 0xff8e.0x6
09bdfa  mov r6,[r8+#0x4]
09bdfe  jmpr cc_NE,0x09be08
09be00  add r8,#0x2
09be02  movb RL6,[r8]
09be04  bclr r6.0x0
09be06  movb [r8],RL6
09be08  LAB_09be08: extr #0x1
09be0a  bset 0xff8e.0x6
09be0c  movb RL4,#0x0
09be0e  mov r6,[r0+]
09be10  mov r8,[r0+]
09be12  rets
*/
