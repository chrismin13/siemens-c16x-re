// imm_challenge_build @ 0b5b3c  (74 bytes)

/* Step PRNG (0b5f32), save seed 0xD7E2, compute 3-byte code 0xD7FB/FA/F9 via 0b5f58 from indexed
   key pair */

void imm_challenge_build(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  undefined1 auStack_4 [2];
  
  imm_prng_step();
  uVar1 = v_imm_prng_state;
  nvm_eeprom_write_field(0xd7e2,auStack_4,1);
  uVar2 = DAT_00d7e2;
  bVar3 = DAT_00d7e4;
  bVar4 = DAT_00d7e4;
  imm_outcode_mix(uVar2,(&v_imm_paired_nvm)[(bVar3 & 0x7f) << 1],
                  *(undefined1 *)((int3)&DAT_00d7ce + (uint3)((bVar4 & 0x7f) << 1) + 1));
  return;
}


/* ---- disassembly ----
0b5b3c  mov [-r0],r6
0b5b3e  sub r0,#0x2
0b5b40  calls 0x0b5f32
0b5b44  mov r4,0xd7ca
0b5b48  shr r4,#0x8
0b5b4a  movb [r0],RL4
0b5b4c  mov r12,#0xd7e2
0b5b50  mov r13,r0
0b5b52  mov r14,#0x1
0b5b54  calls 0x09aad2
0b5b58  movbz r12,0xd7e2
0b5b5c  movbz r4,0xd7e4
0b5b60  shl r4,#0x1
0b5b62  movb RL6,RL4
0b5b64  movbz r4,RL6
0b5b66  movb RL5,[r4+#0xd7d0]
0b5b6a  movbz r13,RL5
0b5b6c  movbz r4,0xd7e4
0b5b70  shl r4,#0x1
0b5b72  movb RL6,RL4
0b5b74  movbz r4,RL6
0b5b76  movb RL5,[r4+#0xd7cf]
0b5b7a  movbz r14,RL5
0b5b7c  calls 0x0b5f58
0b5b80  add r0,#0x2
0b5b82  mov r6,[r0+]
0b5b84  rets
*/
