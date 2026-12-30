// can2_il_request @ 0e3216  (216 bytes)

/* CAN2 interaction/middle layer: codes 0x1D start, 0x1E stop, 0x1F bus-off reinit, 0x20 bus status;
   from below 0x11 status & 0x0E rx activity -> can2_nm_sm 0e3b5a; bad code counts 0xE400 (S75
   09b774) */

void can2_il_request(ushort param_1)

{
  char cVar1;
  undefined1 uVar2;
  
  cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  if (cVar1 == '\x11') {
    DAT_00e55c = 0x16;
    DAT_00e55e = *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
    can2_nm_sm(0xe55c);
  }
  else if (cVar1 == '\x0e') {
    DAT_00e55c = 0x16;
    DAT_00e55e = 0x50;
    can2_nm_sm(0xe55c);
  }
  else if (cVar1 == '\x1d') {
    DAT_00e55a = 0x17;
    can2_drv_api(0xe55a);
    DAT_00e556 = 0x1a;
    can2_hw_request(0xe556);
  }
  else if (cVar1 == '\x1e') {
    DAT_00e55a = 0x18;
    can2_drv_api(0xe55a);
    DAT_00e556 = 0x1b;
    can2_hw_request(0xe556);
  }
  else if (cVar1 == '\x1f') {
    DAT_00e556 = 0x19;
    can2_hw_request(0xe556);
  }
  else if (cVar1 == ' ') {
    DAT_00e556 = 0x1c;
    can2_hw_request(0xe556);
    uVar2 = DAT_00e558;
    *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) = uVar2;
  }
  else {
    cVar1 = DAT_00e400;
    DAT_00e400 = cVar1 + '\x01';
  }
  return;
}


/* ---- disassembly ----
0e3216  mov [-r0],r9
0e3218  mov r9,r12
0e321a  movb RL4,[r9]
0e321c  cmpb RL4,#0x11
0e3220  jmpr cc_EQ,0x0e3242
0e3222  cmpb RL4,#0xe
0e3226  jmpr cc_EQ,0x0e325c
0e3228  cmpb RL4,#0x1d
0e322c  jmpr cc_EQ,0x0e3276
0e322e  cmpb RL4,#0x1e
0e3232  jmpr cc_EQ,0x0e3298
0e3234  cmpb RL4,#0x1f
0e3238  jmpr cc_EQ,0x0e32ba
0e323a  cmpb RL4,#0x20
0e323e  jmpr cc_EQ,0x0e32cc
0e3240  jmpr cc_UC,0x0e32e6
0e3242  LAB_0e3242: movb RL4,#0x16
0e3246  movb 0xe55c,RL4
0e324a  movb RL5,[r9+#0x2]
0e324e  movb 0xe55e,RL5
0e3252  mov r12,#0xe55c
0e3256  calls 0x0e3b5a
0e325a  jmpr cc_UC,0x0e32ea
0e325c  LAB_0e325c: movb RL4,#0x16
0e3260  movb 0xe55c,RL4
0e3264  movb RL5,#0x50
0e3268  movb 0xe55e,RL5
0e326c  mov r12,#0xe55c
0e3270  calls 0x0e3b5a
0e3274  jmpr cc_UC,0x0e32ea
0e3276  LAB_0e3276: movb RL4,#0x17
0e327a  movb 0xe55a,RL4
0e327e  mov r12,#0xe55a
0e3282  calls 0x0e32ee
0e3286  movb RL4,#0x1a
0e328a  movb 0xe556,RL4
0e328e  mov r12,#0xe556
0e3292  calls 0x0e38e2
0e3296  jmpr cc_UC,0x0e32ea
0e3298  LAB_0e3298: movb RL4,#0x18
0e329c  movb 0xe55a,RL4
0e32a0  mov r12,#0xe55a
0e32a4  calls 0x0e32ee
0e32a8  movb RL4,#0x1b
0e32ac  movb 0xe556,RL4
0e32b0  mov r12,#0xe556
0e32b4  calls 0x0e38e2
0e32b8  jmpr cc_UC,0x0e32ea
0e32ba  LAB_0e32ba: movb RL4,#0x19
0e32be  movb 0xe556,RL4
0e32c2  mov r12,#0xe556
0e32c6  calls 0x0e38e2
0e32ca  jmpr cc_UC,0x0e32ea
0e32cc  LAB_0e32cc: movb RL4,#0x1c
0e32d0  movb 0xe556,RL4
0e32d4  mov r12,#0xe556
0e32d8  calls 0x0e38e2
0e32dc  movb RL4,0xe558
0e32e0  movb [r9+#0x2],RL4
0e32e4  jmpr cc_UC,0x0e32ea
0e32e6  LAB_0e32e6: subb 0xe400,0xff1e
0e32ea  LAB_0e32ea: mov r9,[r0+]
0e32ec  rets
*/
