// nvm_vid_ram_to_flash @ 099e22  (330 bytes)

/* Packs 9 ext-RAM VID/adaptation regions from prog_vid_copy_table (0x91C8E, 1814 B < 0x7F1) into
   flash 0x0FF804+ and writes length/neg-length header at 0x0FF800..0x0FF803 via bootloader
   flash-program API 0x0020E, then restores overlay via 099c12 */

void nvm_vid_ram_to_flash(void)

{
  bool bVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  short local_c;
  undefined1 auStack_a [2];
  
  local_c = 0;
  __atomic(3);
  ADDRSEL2 = 0x504;
  DPP2 = 0x417;
  uVar4 = 0x5c8e;
  while (*(short *)((uint3)(uVar4 & 0x3fff) + 0xf0000) != 0) {
    local_c = local_c + *(short *)((uint3)(uVar4 + 2 & 0x3fff) + 0xf0000);
    uVar4 = uVar4 + 4;
  }
  if (local_c + 4U < 0x7f1) {
    DAT_00c046 = 0x53;
    DAT_00c047 = 0xac;
    DAT_00c048 = 0xca;
    DAT_00c049 = 0x35;
    uVar5 = 0x5c8e;
    uVar4 = (ushort)&DAT_0ff804;
    sVar3 = 0xf;
    while (*(short *)((uint3)(uVar5 & 0x3fff) + 0xf0000) != 0) {
      DAT_00c090 = uVar4;
      DAT_00c092 = sVar3;
      DAT_00c096 = *(undefined2 *)((uint3)(uVar5 + 2 & 0x3fff) + 0xf0000);
      DAT_00c094 = *(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0xf0000);
      DAT_00c04a = 0x20;
      sys_call_far_r4r5();
      uVar2 = DAT_00fd0a;
      if ((uVar2 & 1) == 0) break;
      uVar2 = *(ushort *)((uint3)(uVar5 + 2 & 0x3fff) + 0xf0000);
      bVar1 = CARRY2(uVar4,uVar2);
      uVar4 = uVar4 + uVar2;
      sVar3 = sVar3 + (ushort)bVar1;
      uVar5 = uVar5 + 4;
    }
    uVar4 = DAT_00fd0a;
    if ((uVar4 & 1) != 0) {
      DAT_00c090 = 0xf800;
      DAT_00c092 = 0xf;
      DAT_00c096 = 2;
      DAT_00c094 = &local_c;
      DAT_00c04a = 0x20;
      sys_call_far_r4r5();
      DAT_00c090 = 0xf802;
      DAT_00c092 = 0xf;
      DAT_00c096 = 2;
      DAT_00c094 = auStack_a;
      DAT_00c04a = 0x20;
      sys_call_far_r4r5();
    }
    DAT_00c049 = 0;
    DAT_00c048 = 0;
    DAT_00c047 = 0;
    DAT_00c046 = 0;
  }
  nvm_vid_overlay_restore();
  return;
}


/* ---- disassembly ----
099e22  mov [-r0],r9
099e24  mov [-r0],r8
099e26  mov [-r0],r7
099e28  mov [-r0],r6
099e2a  sub r0,#0x4
099e2c  mov r4,#0x0
099e2e  mov [r0],r4
099e30  atomic #0x3
099e32  mov 0xfe1a,#0x504
099e36  mov 0xfe04,#0x417
099e3a  nop
099e3c  mov r9,#0x5c8e
099e40  jmpr cc_UC,0x099e4e
099e42  LAB_099e42: mov r4,[r9+#0x2]
099e46  mov r5,[r0]
099e48  add r5,r4
099e4a  mov [r0],r5
099e4c  add r9,#0x4
099e4e  LAB_099e4e: mov r4,[r9]
099e50  cmp r4,#0x0
099e52  jmpr cc_NE,0x099e42
099e54  mov r4,[r0]
099e56  add r4,#0x4
099e58  cmp r4,#0x7f0
099e5c  jmpa cc_UGT,0x099f5c
099e60  movb RL4,#0x53
099e64  movb 0xc046,RL4
099e68  movb RL5,#0xac
099e6c  movb 0xc047,RL5
099e70  movb RL3,#0xca
099e74  movb 0xc048,RL3
099e78  movb RL2,#0x35
099e7c  movb 0xc049,RL2
099e80  mov r9,#0x5c8e
099e84  mov r7,#0xf804
099e88  mov r8,#0xf
099e8a  jmpr cc_UC,0x099ecc
099e8c  LAB_099e8c: mov 0xc090,r7
099e90  mov 0xc092,r8
099e94  mov r6,r9
099e96  add r6,#0x2
099e98  mov 0xc096,[r6]
099e9c  mov r4,[r9]
099e9e  mov 0xc094,r4
099ea2  movb RL4,#0x20
099ea6  movb 0xc04a,RL4
099eaa  extp 0x0, #0x1
099eae  mov r4,0x20e
099eb2  extp 0x0, #0x1
099eb6  mov r5,0x210
099eba  calls 0x0df536
099ebe  jnb 0xfd0a.0x0,0x099ed2
099ec2  mov r4,[r6]
099ec4  mov r5,#0x0
099ec6  add r7,r4
099ec8  addc r8,r5
099eca  add r9,#0x4
099ecc  LAB_099ecc: mov r4,[r9]
099ece  cmp r4,#0x0
099ed0  jmpr cc_NE,0x099e8c
099ed2  LAB_099ed2: mov r4,[r0]
099ed4  neg r4
099ed6  mov [r0+#0x2],r4
099eda  jnb 0xfd0a.0x0,0x099f4c
099ede  mov r4,#0xf800
099ee2  mov r5,#0xf
099ee4  mov 0xc090,r4
099ee8  mov 0xc092,r5
099eec  mov r2,#0x2
099eee  mov 0xc096,r2
099ef2  mov r3,r0
099ef4  mov 0xc094,r3
099ef8  movb RL4,#0x20
099efc  movb 0xc04a,RL4
099f00  extp 0x0, #0x1
099f04  mov r4,0x20e
099f08  extp 0x0, #0x1
099f0c  mov r5,0x210
099f10  calls 0x0df536
099f14  mov r4,#0xf802
099f18  mov r5,#0xf
099f1a  mov 0xc090,r4
099f1e  mov 0xc092,r5
099f22  mov r2,#0x2
099f24  mov 0xc096,r2
099f28  mov r3,#0x2
099f2a  add r3,r0
099f2c  mov 0xc094,r3
099f30  movb RL4,#0x20
099f34  movb 0xc04a,RL4
099f38  extp 0x0, #0x1
099f3c  mov r4,0x20e
099f40  extp 0x0, #0x1
099f44  mov r5,0x210
099f48  calls 0x0df536
099f4c  LAB_099f4c: movb 0xc049,0xff1c
099f50  movb 0xc048,0xff1c
099f54  movb 0xc047,0xff1c
099f58  movb 0xc046,0xff1c
099f5c  LAB_099f5c: calls 0x099c12
099f60  add r0,#0x4
099f62  mov r6,[r0+]
099f64  mov r7,[r0+]
099f66  mov r8,[r0+]
099f68  mov r9,[r0+]
099f6a  rets
*/
