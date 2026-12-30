// air_maf_fault_coord_10ms @ 0c97f2  (152 bytes)

/* 10 ms (0d27fa): coordinates MAF/TPS/pedal/baro fault inhibit matrix (0xFD50.11..15,
   v_mon_flags_fd52.1) and sets MAF fallback substitution flags 0xFD50.8..10 */

void air_maf_fault_coord_10ms(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar3 = 0;
  uVar1 = v_mon_flags_fd18;
  if ((uVar1 & 0x4000) != 0) {
    uVar3 = 0x3f;
  }
  uVar1 = v_air_maf_fault_flags;
  if ((uVar1 & 1) != 0) {
    uVar3 = uVar3 | 0x1f;
  }
  uVar1 = v_air_maf_fault_flags;
  if (((uVar1 & 2) != 0) || (uVar1 = DAT_00fd78, (uVar1 & 0x800) != 0)) {
    uVar3 = uVar3 | 0x1e;
  }
  uVar1 = v_air_maf_fault_flags;
  if ((((uVar1 & 4) != 0) || (uVar1 = v_air_maf_fault_flags, (uVar1 & 8) != 0)) ||
     (uVar1 = v_air_maf_fault_flags, (uVar1 & 0x10) != 0)) {
    uVar3 = uVar3 | 0x10;
  }
  uVar1 = v_pedal_flags_a;
  if ((uVar1 & 4) != 0) {
    uVar3 = uVar3 | 0x1a;
  }
  uVar1 = v_air_maf_fault_flags;
  if ((((uVar1 & 2) == 0) && (uVar1 = v_air_maf_fault_flags, (uVar1 & 4) == 0)) &&
     ((uVar1 = v_air_maf_fault_flags, (uVar1 & 8) == 0 &&
      ((uVar1 = v_air_maf_fault_flags, (uVar1 & 0x10) == 0 &&
       (uVar1 = v_air_maf_fault_flags, (uVar1 & 1) == 0)))))) {
    uVar1 = v_air_maf_fault_flags;
    v_air_maf_fault_flags = uVar1 & 0xfbff;
    uVar1 = v_air_maf_fault_flags;
    v_air_maf_fault_flags = uVar1 & 0xfdff;
    uVar1 = v_air_maf_fault_flags;
    v_air_maf_fault_flags = uVar1 & 0xfeff;
  }
  else {
    uVar1 = v_air_maf_fault_flags;
    v_air_maf_fault_flags = uVar1 | 0x400;
    uVar1 = v_air_maf_fault_flags;
    v_air_maf_fault_flags = uVar1 | 0x200;
    uVar1 = v_air_maf_fault_flags;
    v_air_maf_fault_flags = uVar1 | 0x100;
  }
  uVar1 = v_air_maf_fault_flags;
  if ((uVar1 & 0x20) != 0) {
    uVar1 = v_mon_flags_fd52;
    v_mon_flags_fd52 = uVar1 | 1;
  }
  uVar2 = v_air_maf_fault_flags;
  uVar1 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar1 & 0xf7ff | (uVar3 & 1) << 0xb;
  uVar2 = v_air_maf_fault_flags;
  uVar1 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar1 & 0xefff | ((uVar3 & 2) >> 1) << 0xc;
  uVar2 = v_air_maf_fault_flags;
  uVar1 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar1 & 0xdfff | ((uVar3 & 4) >> 2) << 0xd;
  uVar2 = v_air_maf_fault_flags;
  uVar1 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar1 & 0xbfff | ((uVar3 & 8) >> 3) << 0xe;
  uVar2 = v_air_maf_fault_flags;
  uVar1 = v_air_maf_fault_flags;
  v_air_maf_fault_flags = uVar1 & 0x7fff | ((uVar3 & 0x10) >> 4) << 0xf;
  uVar2 = v_mon_flags_fd52;
  uVar1 = v_mon_flags_fd52;
  v_mon_flags_fd52 = uVar1 & 0xfffd | (uVar3 >> 5) << 1;
  return;
}


/* ---- disassembly ----
0c97f2  mov [-r0],r9
0c97f4  bclr r9.0x0
0c97f6  bclr r9.0x1
0c97f8  bclr r9.0x2
0c97fa  bclr r9.0x3
0c97fc  bclr r9.0x4
0c97fe  bclr r9.0x5
0c9800  jnb 0xfd18.0xe,0x0c9810
0c9804  bset r9.0x5
0c9806  bset r9.0x4
0c9808  bset r9.0x3
0c980a  bset r9.0x2
0c980c  bset r9.0x1
0c980e  bset r9.0x0
0c9810  LAB_0c9810: jnb 0xfd50.0x0,0x0c981e
0c9814  bset r9.0x4
0c9816  bset r9.0x0
0c9818  bset r9.0x3
0c981a  bset r9.0x2
0c981c  bset r9.0x1
0c981e  LAB_0c981e: jb 0xfd50.0x1,0x0c9826
0c9822  jnb 0xfd78.0xb,0x0c982e
0c9826  LAB_0c9826: bset r9.0x4
0c9828  bset r9.0x3
0c982a  bset r9.0x2
0c982c  bset r9.0x1
0c982e  LAB_0c982e: jb 0xfd50.0x2,0x0c983a
0c9832  jb 0xfd50.0x3,0x0c983a
0c9836  jnb 0xfd50.0x4,0x0c983c
0c983a  LAB_0c983a: bset r9.0x4
0c983c  LAB_0c983c: jnb 0xfd60.0x2,0x0c9846
0c9840  bset r9.0x4
0c9842  bset r9.0x3
0c9844  bset r9.0x1
0c9846  LAB_0c9846: jb 0xfd50.0x1,0x0c985a
0c984a  jb 0xfd50.0x2,0x0c985a
0c984e  jb 0xfd50.0x3,0x0c985a
0c9852  jb 0xfd50.0x4,0x0c985a
0c9856  jnb 0xfd50.0x0,0x0c9862
0c985a  LAB_0c985a: bset 0xfd50.0xa
0c985c  bset 0xfd50.0x9
0c985e  bset 0xfd50.0x8
0c9860  jmpr cc_UC,0x0c9868
0c9862  LAB_0c9862: bclr 0xfd50.0xa
0c9864  bclr 0xfd50.0x9
0c9866  bclr 0xfd50.0x8
0c9868  LAB_0c9868: jnb 0xfd50.0x5,0x0c986e
0c986c  bset 0xfd52.0x0
0c986e  LAB_0c986e: bmov 0xfd50.0xb,r9.0x0
0c9872  bmov 0xfd50.0xc,r9.0x1
0c9876  bmov 0xfd50.0xd,r9.0x2
0c987a  bmov 0xfd50.0xe,r9.0x3
0c987e  bmov 0xfd50.0xf,r9.0x4
0c9882  bmov 0xfd52.0x1,r9.0x5
0c9886  mov r9,[r0+]
0c9888  rets
*/
