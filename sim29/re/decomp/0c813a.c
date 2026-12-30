// air_maf_implied_map_calc @ 0c813a  (40 bytes)

/* Segment (0c7c3e): computes virtual steady manifold pressure implied by filtered MAF + Dual-VVT
   VE: 0xD05E = (0xD0E6 + 0xD0A4) * 2048 / 0xD0A6 */

void air_maf_implied_map_calc(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar2 = v_air_maf_filt;
  uVar1 = v_air_ve_offset;
  uVar3 = v_air_ve_slope;
  uVar3 = lib_div_u32_u16_rnd_sat
                    ((uVar2 + uVar1) * 0x800,(ushort)CARRY2(uVar2,uVar1) << 0xb | uVar2 + uVar1 >> 5
                     ,uVar3);
  v_air_map_maf_implied = uVar3;
  return;
}


/* ---- disassembly ----
0c813a  mov r12,0xd0e6
0c813e  mov r13,#0x0
0c8140  mov r4,0xd0a4
0c8144  mov r5,#0x0
0c8146  add r12,r4
0c8148  addc r13,r5
0c814a  mov r2,r12
0c814c  shl r12,#0xb
0c814e  shl r13,#0xb
0c8150  shr r2,#0x5
0c8152  or r13,r2
0c8154  mov r14,0xd0a6
0c8158  calls 0x09888e
0c815c  mov 0xd05e,r4
0c8160  ret
*/
