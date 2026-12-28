// air_intake_switch @ 0d574a  (162 bytes)

/* 100 ms intake flap B (FDCC.3/odrvA.3, state FD7A.2): step map 750DB is all zero in SA58300A, so
   it never switches */

void air_intake_switch(void)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  
  if (((((v_eng_flags & 1) == 0) && (c_intake_sw_ect_min < v_ect)) && ((v_air_flags & 0x10) == 0))
     && (v_rpm32 < c_air_flap_b_max_rpm32)) {
    bVar2 = lib_absdiff_u8(v_rpm32,DAT_00cbdf);
    if (((c_intake_sw_rpm_hyst < bVar2) ||
        (uVar3 = lib_absdiff_u16(v_demand_maxsel,DAT_00e6e2), uVar1 = DAT_00fd7a,
        c_intake_sw_dem_hyst < uVar3)) && (uVar1 = DAT_00fd7a, (DAT_00fd7a & 0x10) == 0)) {
      lib_step2d_u8_x8y16(0xa5f2,v_rpm32,v_demand_maxsel);
      uVar3 = (PSW & 8) >> 3 ^ 1;
      PSW = PSW & 0xffbf | uVar3 << 6;
      uVar1 = DAT_00fd7a & 0xfffb | uVar3 << 2;
      if ((bool)((byte)uVar3 ^ (byte)((DAT_00fd7a & 0x20) >> 5))) {
        DAT_00cbde = 2;
        if (uVar3 == 0) {
          DAT_00fdcc = DAT_00fdcc & 0xfff7;
          v_odrvA_out = v_odrvA_out & 0xfff7;
        }
        else {
          DAT_00fdcc = DAT_00fdcc | 8;
          v_odrvA_out = v_odrvA_out | 8;
        }
        DAT_00cbdf = v_rpm32;
        DAT_00e6e2 = v_demand_maxsel;
        uVar1 = DAT_00fd7a & 0xffdb | uVar3 << 2 | 8 | uVar3 << 5;
      }
    }
    DAT_00fd7a = uVar1;
    return;
  }
  DAT_00fd7a = DAT_00fd7a & 0xffdb;
  DAT_00cbdf = 0;
  DAT_00e6e2 = 0;
  DAT_00fdcc = DAT_00fdcc & 0xfff7;
  v_odrvA_out = v_odrvA_out & 0xfff7;
  return;
}


/* ---- disassembly ----
0d574a  jb 0xfdbe.0x0,0x0d5766
0d574e  movb RL1,0xcb55
0d5752  cmpb RL1,0x385
0d5756  jmpr cc_ULE,0x0d5766
0d5758  jb 0xfd54.0x4,0x0d5766
0d575c  movb RL2,0xcada
0d5760  cmpb RL2,0x27a
0d5764  jmpr cc_C,0x0d5778
0d5766  LAB_0d5766: bclr 0xfd7a.0x5
0d5768  bclr 0xfd7a.0x2
0d576a  movb 0xcbdf,0xff1c
0d576e  mov 0xe6e2,0xff1c
0d5772  bclr 0xfdcc.0x3
0d5774  bclr 0xfdca.0x3
0d5776  rets
0d5778  LAB_0d5778: movbz r12,0xcada
0d577c  movbz r13,0xcbdf
0d5780  calls 0x0a4e82
0d5784  cmpb RL4,0x264
0d5788  jmpr cc_UGT,0x0d579c
0d578a  mov r12,0xe5ec
0d578e  mov r13,0xe6e2
0d5792  calls 0x0a4ea8
0d5796  cmp r4,0x5c2
0d579a  jmpr cc_ULE,0x0d57ea
0d579c  LAB_0d579c: jb 0xfd7a.0x4,0x0d57ea
0d57a0  mov r12,#0xa5f2
0d57a4  movbz r13,0xcada
0d57a8  mov r14,0xe5ec
0d57ac  calls 0x0a40f0
0d57b0  cmpb RL4,#0x0
0d57b2  bmovn 0xff10.0x6,0xff10.0x3
0d57b6  bmov 0xfd7a.0x2,0xff10.0x6
0d57ba  bcmp 0xfd7a.0x2,0xfd7a.0x5
0d57be  jmpr cc_NN,0x0d57ea
0d57c0  bset 0xfd7a.0x3
0d57c2  movb RL1,#0x2
0d57c4  movb 0xcbde,RL1
0d57c8  jb 0xfd7a.0x2,0x0d57d2
0d57cc  bclr 0xfdcc.0x3
0d57ce  bclr 0xfdca.0x3
0d57d0  jmpr cc_UC,0x0d57d6
0d57d2  LAB_0d57d2: bset 0xfdcc.0x3
0d57d4  bset 0xfdca.0x3
0d57d6  LAB_0d57d6: movb RL1,0xcada
0d57da  movb 0xcbdf,RL1
0d57de  mov r12,0xe5ec
0d57e2  mov 0xe6e2,r12
0d57e6  bmov 0xfd7a.0x5,0xfd7a.0x2
0d57ea  LAB_0d57ea: rets
*/
