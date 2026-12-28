// imm_challenge_gen @ 0e0c22  (118 bytes)

/* immobiliser challenge generator: advance two 32-bit LCGs 0xCCF8 and 0xCCFC, each multiplied by a
   word from program 0x905F2 + 2*(0xCC99 & 3) (indexed [r3+] from base 0x85F2 through DPP2,
   0x0e0c28) and incremented by the start counter 0xCC99, producing challenge bytes 0xCCBD..0xCCC0
   and setting 0xCCAC = 2. Multipliers are in the PROGRAM at 0x905F2, not calibration 0x705F2
   (CORRECTS 13_0dc.tsv; see 45_air_throttle_sensors.md). Callers imm_task (0b1076), imm_start_check
   (0b1274), imm_rx_0x380_eval (0b1344) */

void imm_challenge_gen(void)

{
  short sVar1;
  int iVar2;
  
  DAT_00ccac = 2;
  sVar1 = (v_imm_start_cnt & 3) * 2;
  iVar2 = (uint)*(ushort *)((uint3)(sVar1 + 0x85f2U & 0x3fff) + 0x70000) *
          (uint)(v_imm_lcg1 + v_imm_start_cnt) +
          (uint)(DAT_00ccfa + (ushort)CARRY2(v_imm_lcg1,(ushort)v_imm_start_cnt));
  v_imm_lcg1 = (short)iVar2;
  DAT_00ccfa = (short)((uint)iVar2 >> 0x10);
  DAT_00ccbe = (char)iVar2;
  v_imm_challenge = (char)((uint)iVar2 >> 8);
  iVar2 = (uint)*(ushort *)((uint3)(sVar1 + 0x85f4U & 0x3fff) + 0x70000) *
          (uint)(v_imm_lcg2 + v_imm_start_cnt) +
          (uint)(DAT_00ccfe + (ushort)CARRY2(v_imm_lcg2,(ushort)v_imm_start_cnt));
  v_imm_lcg2 = (short)iVar2;
  DAT_00ccfe = (short)((uint)iVar2 >> 0x10);
  DAT_00ccc0 = (char)iVar2;
  DAT_00ccbf = (char)((uint)iVar2 >> 8);
  return;
}


/* ---- disassembly ----
0e0c22  movb RL4,#0x2
0e0c24  movb 0xccac,RL4
0e0c28  mov r3,#0x85f2
0e0c2c  movbz r2,0xcc99
0e0c30  and r2,#0x3
0e0c32  add r3,r2
0e0c34  add r3,r2
0e0c36  mov r12,0xccf8
0e0c3a  mov r13,0xccfa
0e0c3e  movbz r2,0xcc99
0e0c42  add r12,r2
0e0c44  addc r13,#0x0
0e0c46  mov r2,[r3+]
0e0c48  mulu r2,r12
0e0c4a  mov r12,#0x0
0e0c4c  add r13,0xfe0e
0e0c50  addc r12,0xfe0c
0e0c54  mov 0xccf8,r13
0e0c58  mov 0xccfa,r12
0e0c5c  mov r4,r13
0e0c5e  movb 0xccbe,RL4
0e0c62  movb 0xccbd,RH4
0e0c66  mov r12,0xccfc
0e0c6a  mov r13,0xccfe
0e0c6e  movbz r2,0xcc99
0e0c72  add r12,r2
0e0c74  addc r13,#0x0
0e0c76  mov r2,[r3+]
0e0c78  mulu r2,r12
0e0c7a  mov r12,#0x0
0e0c7c  add r13,0xfe0e
0e0c80  addc r12,0xfe0c
0e0c84  mov 0xccfc,r13
0e0c88  mov 0xccfe,r12
0e0c8c  mov r4,r13
0e0c8e  movb 0xccc0,RL4
0e0c92  movb 0xccbf,RH4
0e0c96  rets
*/
