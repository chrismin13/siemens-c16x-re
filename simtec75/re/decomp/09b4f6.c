// nvm_calram_flash_a @ 09b4f6  (302 bytes)

/* development tool code: at power-down writes the calibration as edited in the overlay RAM back
   into calibration flash 0x70000 to 0x7EFEF, 255 bytes at a time through the boot program service
   0x20C, and finally the "valid" marker at 0x7EFF0. Runs only after a CCP command on the second CAN
   bus set 0xFD84.1 and the sector was erased (09b334) */

void nvm_calram_flash_a(void)

{
  bool bVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar5 = 0;
  uVar6 = 7;
  uVar2 = 0;
  sVar3 = 7;
  v_flash_unlock_keys = 0x53;
  DAT_00f3b7 = 0xac;
  DAT_00f3b8 = 0xca;
  DAT_00f3b9 = 0x35;
  do {
    uVar4 = 0;
    if (uVar6 - 7 == (ushort)(uVar5 < 0xefef) && uVar5 == 0xefef ||
        (uVar6 < 7 || uVar6 == 7 && uVar5 < 0xefef)) {
      do {
        (&DAT_00c200)[uVar4] = *(undefined1 *)((uint3)uVar5 + (uint3)uVar6 * 0x10000);
        bVar1 = 0xfffe < uVar5;
        uVar5 = uVar5 + 1;
        uVar6 = uVar6 + bVar1;
        uVar4 = uVar4 + 1;
        if (0xfe < uVar4) break;
      } while (uVar6 - 7 == (ushort)(uVar5 < 0xefef) && uVar5 == 0xefef ||
               (uVar6 < 7 || uVar6 == 7 && uVar5 < 0xefef));
    }
    ADDRSEL2 = 0x402;
    v_flash_svc_key = 0x20;
    DAT_00f3a6 = 0xc200;
    v_flash_svc_args = uVar2;
    DAT_00f3a4 = sVar3;
    DAT_00f3a8 = uVar4;
    sys_call_far_r4r5();
    bVar1 = CARRY2(uVar2,uVar4);
    uVar2 = uVar2 + uVar4;
    sVar3 = sVar3 + (ushort)bVar1;
    if (((uVar6 - 7 != (ushort)(uVar5 < 0xefef) || uVar5 != 0xefef) &&
         (6 < uVar6 && (uVar6 != 7 || uVar5 >= 0xefef))) || ((DAT_00fd14 & 0x1000) == 0)) {
      if ((DAT_00fd14 & 0x1000) != 0) {
        DAT_00c200 = 0x42;
        DAT_00c201 = 0x24;
        DAT_00c202 = 0x48;
        DAT_00c203 = 0x90;
        v_flash_svc_key = 0x20;
        v_flash_svc_args = 0xeff0;
        DAT_00f3a4 = 7;
        DAT_00f3a8 = 4;
        DAT_00f3a6 = 0xc200;
        sys_call_far_r4r5();
      }
      DAT_00f3b9 = 0;
      DAT_00f3b8 = 0;
      DAT_00f3b7 = 0;
      v_flash_unlock_keys = 0;
      ADDRSEL2 = 0x402;
      return;
    }
  } while( true );
}


/* ---- disassembly ----
09b4f6  mov [-r0],r9
09b4f8  mov [-r0],r8
09b4fa  mov r13,#0x0
09b4fc  mov r14,#0x7
09b4fe  mov r8,#0x0
09b500  mov r9,#0x7
09b502  movb RL1,#0x53
09b506  movb 0xf3b6,RL1
09b50a  movb RL2,#0xac
09b50e  movb 0xf3b7,RL2
09b512  movb RL3,#0xca
09b516  movb 0xf3b8,RL3
09b51a  movb RL4,#0x35
09b51e  movb 0xf3b9,RL4
09b522  LAB_09b522: mov 0xfe1a,#0x406
09b526  mov r12,#0x0
09b528  mov r15,r13
09b52a  mov r1,r14
09b52c  mov r2,#0xefef
09b530  mov r3,#0x7
09b532  sub r15,r2
09b534  subc r1,r3
09b536  jmpr cc_UGT,0x09b55c
09b538  LAB_09b538: exts r14, #0x1
09b53a  movb RL1,[r13]
09b53c  movb [r12+#0xc200],RL1
09b540  add r13,#0x1
09b542  addc r14,#0x0
09b544  add r12,#0x1
09b546  cmp r12,#0xff
09b54a  jmpr cc_NC,0x09b55c
09b54c  mov r15,r13
09b54e  mov r1,r14
09b550  mov r2,#0xefef
09b554  mov r3,#0x7
09b556  sub r15,r2
09b558  subc r1,r3
09b55a  jmpr cc_ULE,0x09b538
09b55c  LAB_09b55c: mov 0xfe1a,#0x402
09b560  movb RL1,#0x20
09b564  movb 0xc199,RL1
09b568  mov 0xf3a2,r8
09b56c  mov 0xf3a4,r9
09b570  mov 0xf3a8,r12
09b574  mov r15,#0xc200
09b578  mov 0xf3a6,r15
09b57c  mov [-r0],r14
09b57e  mov [-r0],r13
09b580  mov [-r0],r12
09b582  extp 0x0, #0x2
09b586  mov r4,0x20c
09b58a  mov r5,0x20e
09b58e  calls 0x0bfff8
09b592  mov r12,[r0+]
09b594  mov r13,[r0+]
09b596  mov r14,[r0+]
09b598  mov r15,#0x0
09b59a  add r8,r12
09b59c  addc r9,r15
09b59e  mov r12,r13
09b5a0  mov r1,r14
09b5a2  mov r2,#0xefef
09b5a6  mov r3,#0x7
09b5a8  sub r12,r2
09b5aa  subc r1,r3
09b5ac  jmpr cc_UGT,0x09b5b2
09b5ae  jb 0xfd14.0xc,0x09b522
09b5b2  LAB_09b5b2: jnb 0xfd14.0xc,0x09b60a
09b5b6  movb RL1,#0x42
09b5ba  movb 0xc200,RL1
09b5be  movb RL2,#0x24
09b5c2  movb 0xc201,RL2
09b5c6  movb RL3,#0x48
09b5ca  movb 0xc202,RL3
09b5ce  movb RL4,#0x90
09b5d2  movb 0xc203,RL4
09b5d6  movb RL5,#0x20
09b5da  movb 0xc199,RL5
09b5de  mov r8,#0xeff0
09b5e2  mov r9,#0x7
09b5e4  mov 0xf3a2,r8
09b5e8  mov 0xf3a4,r9
09b5ec  mov r12,#0x4
09b5ee  mov 0xf3a8,r12
09b5f2  mov r13,#0xc200
09b5f6  mov 0xf3a6,r13
09b5fa  extp 0x0, #0x2
09b5fe  mov r4,0x20c
09b602  mov r5,0x20e
09b606  calls 0x0bfff8
09b60a  LAB_09b60a: movb 0xf3b9,0xff1c
09b60e  movb 0xf3b8,0xff1c
09b612  movb 0xf3b7,0xff1c
09b616  movb 0xf3b6,0xff1c
09b61a  mov 0xfe1a,#0x402
09b61e  mov r8,[r0+]
09b620  mov r9,[r0+]
09b622  rets
*/
