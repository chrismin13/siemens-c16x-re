// can2_rx_frame_indication @ 09be14  (162 bytes)

/* CAN2 frame was received: takes the object from list 0xF7DA, copies length and data to 0xFBA2 and
   hands it to the message layer (code 0x0F), which runs the receive callback. The first frame after
   set-up also sets 0xFD92.11 and is reported (code 0x0E) (09be14). Runs for interrupt note bit 1 =
   received. CORRECTS: this and 09bdc6 had their names swapped */

undefined1 can2_rx_frame_indication(short param_1)

{
  ushort uVar1;
  byte bVar2;
  
  if ((DAT_00fd92 & 0x800) == 0) {
    DAT_00fd92 = DAT_00fd92 | 0x800;
    DAT_00fbac = 0xe;
    can2_il_request(0xfbac);
  }
  bVar2 = can2_pend_pop(param_1 + 6);
  DAT_00fb9e = 0xf;
  DAT_00fba0 = *(short *)((uint3)bVar2 * 2 + 0xfbb4);
  uVar1 = *(ushort *)((uint3)(DAT_00fba0 + 4U & 0x3fff) + 0x70000);
  DAT_00fba2 = *(byte *)((uint3)(uVar1 + 6 & 0x3fff) + 0x70000) >> 4;
  can2_memcpy_thunk(0xfba3,uVar1 + 7,8);
  if (bVar2 == 0xe) {
    DAT_00f7dc = *(undefined2 *)((uint3)(uVar1 + 2 & 0x3fff) + 0x70000);
    can2_drv_api(0xfb9e);
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 0x55df;
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 0xfffd;
  }
  else {
    can2_drv_api(0xfb9e);
  }
  CC11IC = CC11IC & 0xffbf;
  if (*(short *)((uint3)(param_1 + 6U & 0x3fff) + 0x70000) == 0) {
    *(byte *)((uint3)(param_1 + 2U & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(param_1 + 2U & 0x3fff) + 0x70000) & 0xfd;
  }
  CC11IC = CC11IC | 0x40;
  return 0;
}


/* ---- disassembly ----
09be14  mov [-r0],r9
09be16  mov [-r0],r8
09be18  mov [-r0],r6
09be1a  mov r9,r12
09be1c  jb 0xfd92.0xb,0x09be30
09be20  bset 0xfd92.0xb
09be22  movb RL1,#0xe
09be24  movb 0xfbac,RL1
09be28  mov r12,#0xfbac
09be2c  calls 0x09b774
09be30  LAB_09be30: mov r12,r9
09be32  add r12,#0x6
09be34  calls 0x09bda2
09be38  movb RL6,RL4
09be3a  movb RL1,#0xf
09be3c  movb 0xfb9e,RL1
09be40  movbz r8,RL6
09be42  shl r8,#0x1
09be44  mov r12,[r8+#0xfbb4]
09be48  mov r8,[r12+#0x4]
09be4c  mov 0xfba0,r12
09be50  movb RL2,[r8+#0x6]
09be54  movbz r2,RL2
09be56  shr r2,#0x4
09be58  movb 0xfba2,RL2
09be5c  mov r12,#0xfba3
09be60  mov r13,r8
09be62  add r13,#0x7
09be64  mov r14,#0x8
09be66  calls 0x09bf64
09be6a  cmpb RL6,#0xe
09be6e  jmpr cc_NE,0x09be8e
09be70  mov r6,[r8+#0x2]
09be74  mov 0xf7dc,r6
09be78  mov r12,#0xfb9e
09be7c  calls 0x09b834
09be80  mov r6,#0x55df
09be84  mov [r8],r6
09be86  mov r12,#0xfffd
09be8a  mov [r8],r12
09be8c  jmpr cc_UC,0x09be96
09be8e  LAB_09be8e: mov r12,#0xfb9e
09be92  calls 0x09b834
09be96  LAB_09be96: extr #0x1
09be98  bclr 0xff8e.0x6
09be9a  mov r8,[r9+#0x6]
09be9e  jmpr cc_NE,0x09bea8
09bea0  add r9,#0x2
09bea2  movb RL6,[r9]
09bea4  bclr r6.0x1
09bea6  movb [r9],RL6
09bea8  LAB_09bea8: extr #0x1
09beaa  bset 0xff8e.0x6
09beac  movb RL4,#0x0
09beae  mov r6,[r0+]
09beb0  mov r8,[r0+]
09beb2  mov r9,[r0+]
09beb4  rets
*/
