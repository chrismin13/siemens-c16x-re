// nvm_calram_flash_b @ 09b624  (312 bytes)

/* development tool code: at power-down stores nine blocks of RAM (list at program 0x908A4, 0xC300
   to 0xC735) in flash at 0x7F004, with their length at 0x7F000 and CRC-16 at 0x7F002, so that
   nvm_calram_patch_restore can put them back at the next start. Runs only after a CCP command set
   0xFD84.2 */

void nvm_calram_flash_b(void)

{
  bool bVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  ushort *puVar6;
  short local_4;
  undefined1 auStack_2 [2];
  
  local_4 = 0;
  uVar3 = 0x88a4;
  sVar2 = local_4;
  sVar5 = c_cru_overspeed_thr;
  while (sVar5 != 0) {
    sVar2 = sVar2 + *(short *)((uint3)(uVar3 + 2 & 0x3fff) + 0x70000);
    uVar3 = uVar3 + 4;
    sVar5 = *(short *)((uint3)(uVar3 & 0x3fff) + 0x70000);
  }
  if (sVar2 + 4U < (ushort)&PTR_DAT_071001) {
    v_flash_unlock_keys = 0x53;
    DAT_00f3b7 = 0xac;
    DAT_00f3b8 = 0xca;
    DAT_00f3b9 = 0x35;
    uVar4 = 0x88a4;
    uVar3 = (ushort)&DAT_07f004;
    sVar5 = 7;
    if (c_cru_overspeed_thr == 0) {
      puVar6 = (ushort *)0x0;
    }
    else {
      do {
        v_flash_svc_key = 0x20;
        puVar6 = (ushort *)(uVar4 + 2);
        DAT_00f3a8 = *(undefined2 *)((uint3)((ushort)puVar6 & 0x3fff) + 0x70000);
        DAT_00f3a6 = *(short **)((uint3)(uVar4 & 0x3fff) + 0x70000);
        v_flash_svc_args = uVar3;
        DAT_00f3a4 = sVar5;
        sys_call_far_r4r5();
        if ((DAT_00fd14 & 0x1000) == 0) break;
        bVar1 = CARRY2(uVar3,*puVar6);
        uVar3 = uVar3 + *puVar6;
        sVar5 = sVar5 + (ushort)bVar1;
        uVar4 = uVar4 + 4;
        puVar6 = (ushort *)0x0;
      } while (*(short *)((uint3)(uVar4 & 0x3fff) + 0x70000) != 0);
    }
    nvm_crc16_far(0x3004,0x1f,sVar2,puVar6);
    if ((DAT_00fd14 & 0x1000) != 0) {
      v_flash_svc_key = 0x20;
      v_flash_svc_args = 0xf000;
      DAT_00f3a4 = 7;
      DAT_00f3a8 = 2;
      DAT_00f3a6 = &local_4;
      sys_call_far_r4r5();
      v_flash_svc_key = 0x20;
      v_flash_svc_args = 0xf002;
      DAT_00f3a4 = 7;
      DAT_00f3a8 = 2;
      DAT_00f3a6 = (short *)auStack_2;
      sys_call_far_r4r5();
    }
    DAT_00f3b9 = 0;
    DAT_00f3b8 = 0;
    DAT_00f3b7 = 0;
    v_flash_unlock_keys = 0;
  }
  return;
}


/* ---- disassembly ----
09b624  sub r0,#0x4
09b626  mov r12,#0x0
09b628  mov [r0],r12
09b62a  mov r12,#0x88a4
09b62e  mov r13,[r12]
09b630  jmpr cc_EQ,0x09b642
09b632  LAB_09b632: mov r13,[r12+#0x2]
09b636  mov r14,[r0]
09b638  add r14,r13
09b63a  mov [r0],r14
09b63c  add r12,#0x4
09b63e  mov r13,[r12]
09b640  jmpr cc_NE,0x09b632
09b642  LAB_09b642: mov r12,[r0]
09b644  add r12,#0x4
09b646  cmp r12,#0x1000
09b64a  jmpa cc_UGT,0x09b758
09b64e  movb RL1,#0x53
09b652  movb 0xf3b6,RL1
09b656  movb RL2,#0xac
09b65a  movb 0xf3b7,RL2
09b65e  movb RL3,#0xca
09b662  movb 0xf3b8,RL3
09b666  movb RL4,#0x35
09b66a  movb 0xf3b9,RL4
09b66e  mov r12,#0x88a4
09b672  mov r13,#0xf004
09b676  mov r14,#0x7
09b678  mov r15,[r12]
09b67a  jmpr cc_EQ,0x09b6cc
09b67c  LAB_09b67c: movb RL1,#0x20
09b680  movb 0xc199,RL1
09b684  mov 0xf3a2,r13
09b688  mov 0xf3a4,r14
09b68c  mov r15,r12
09b68e  add r15,#0x2
09b690  mov 0xf3a8,[r15]
09b694  mov r2,[r12]
09b696  mov 0xf3a6,r2
09b69a  mov [-r0],r13
09b69c  mov [-r0],r14
09b69e  mov [-r0],r15
09b6a0  mov [-r0],r12
09b6a2  extp 0x0, #0x2
09b6a6  mov r4,0x20c
09b6aa  mov r5,0x20e
09b6ae  calls 0x0bfff8
09b6b2  mov r12,[r0+]
09b6b4  mov r15,[r0+]
09b6b6  mov r14,[r0+]
09b6b8  mov r13,[r0+]
09b6ba  jnb 0xfd14.0xc,0x09b6cc
09b6be  mov r15,[r15]
09b6c0  mov r1,#0x0
09b6c2  add r13,r15
09b6c4  addc r14,r1
09b6c6  add r12,#0x4
09b6c8  mov r15,[r12]
09b6ca  jmpr cc_NE,0x09b67c
09b6cc  LAB_09b6cc: mov r12,#0x3004
09b6d0  mov r13,#0x1f
09b6d4  mov r14,[r0]
09b6d6  calls 0x0e0000
09b6da  mov [r0+#0x2],r4
09b6de  jnb 0xfd14.0xc,0x09b748
09b6e2  movb RL1,#0x20
09b6e6  movb 0xc199,RL1
09b6ea  mov r12,#0xf000
09b6ee  mov r13,#0x7
09b6f0  mov 0xf3a2,r12
09b6f4  mov 0xf3a4,r13
09b6f8  mov r14,#0x2
09b6fa  mov 0xf3a8,r14
09b6fe  mov r15,r0
09b700  mov 0xf3a6,r15
09b704  extp 0x0, #0x2
09b708  mov r4,0x20c
09b70c  mov r5,0x20e
09b710  calls 0x0bfff8
09b714  movb RL1,#0x20
09b718  movb 0xc199,RL1
09b71c  mov r12,#0xf002
09b720  mov r13,#0x7
09b722  mov 0xf3a2,r12
09b726  mov 0xf3a4,r13
09b72a  mov r14,#0x2
09b72c  mov 0xf3a8,r14
09b730  mov r15,#0x2
09b732  add r15,r0
09b734  mov 0xf3a6,r15
09b738  extp 0x0, #0x2
09b73c  mov r4,0x20c
09b740  mov r5,0x20e
09b744  calls 0x0bfff8
09b748  LAB_09b748: movb 0xf3b9,0xff1c
09b74c  movb 0xf3b8,0xff1c
09b750  movb 0xf3b7,0xff1c
09b754  movb 0xf3b6,0xff1c
09b758  LAB_09b758: add r0,#0x4
09b75a  rets
*/
