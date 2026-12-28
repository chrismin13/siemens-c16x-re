// fuel_cons_integrate @ 0b67f2  (306 bytes)

/* Every 10 ms (task 0x45): works out the petrol used. Injector open time since the last pass
   (09600e) x flow map 0x7C832 (by outside minus manifold pressure) x trim (0x7017B + 128)/256
   (stock 128 = 1.0) / 187 is added to the 32-bit total 0xD1DA:D1DC (1 count = 2^-31 litre), and the
   same / 256 to 0xD1DE:D1E0; 0xD1E2:D1E4 gets the mean of 0x701B6 (20) passes. The totals stay 0
   while FD46.8 is set: ignition off and the first 300 passes (3 s) after it comes on (counter
   0xD1EA). FD46.9 (nothing reads it) is set with the ignition off or while an injector output fault
   P0201 to P0204 (FDA0.10 to .13) or the fuel trim fault P0169 (FDAC.5) is present. On LPG it goes
   on counting: it sees only the injector pulses the ECU gives, not which fuel they stand for */

void fuel_cons_integrate(void)

{
  int iVar1;
  int iVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  uint uVar6;
  undefined4 uVar7;
  
  sVar3 = DAT_00d1ea;
  if ((v_pwr_flags & 0x800) == 0) {
    DAT_00d1ea = 300;
    DAT_00fd46 = DAT_00fd46 | 0x100;
    iVar2 = 0;
    iVar1 = 0;
    DAT_00d1ec = 0;
    uVar6 = 0;
    uVar7 = 0;
  }
  else {
    if (DAT_00d1ea == 0) {
      DAT_00fd46 = DAT_00fd46 & 0xfeff;
    }
    else {
      DAT_00d1ea = DAT_00d1ea + -1;
    }
    DAT_00d1e6 = inj_time_acc_delta(sVar3);
    lib_axis_set_a_u16(0x1344,0x1c,v_baro_minus_map);
    uVar4 = lib_split1d_u16(0x832,0x1f);
    uVar5 = lib_mul_u16_shrn_sat(uVar4,c_fuel_cons_trim + 0x80,8);
    uVar6 = lib_div_u32_u16_rnd_u32
                      ((short)((uint)DAT_00d1e6 * (uint)uVar5),
                       (short)((uint)DAT_00d1e6 * (uint)uVar5 >> 0x10),0xbb);
    if ((DAT_00fd46 & 0x100) != 0) {
      iVar2 = 0;
      iVar1 = 0;
      uVar7 = CONCAT22(DAT_00d1e4,v_fuel_avg);
      uVar6 = CONCAT22(DAT_00d1f0,DAT_00d1ee);
      goto LAB_0b691e;
    }
    iVar2 = uVar6 + CONCAT22(DAT_00d1dc,v_fuel_total);
    v_fuel_total = (undefined2)iVar2;
    DAT_00d1dc = (undefined2)((uint)iVar2 >> 0x10);
    iVar1 = (uVar6 >> 8) + CONCAT22(DAT_00d1e0,v_fuel_total_div256);
    v_fuel_total_div256 = (undefined2)iVar1;
    DAT_00d1e0 = (undefined2)((uint)iVar1 >> 0x10);
    DAT_00d1ec = DAT_00d1ec + 1;
    uVar7 = CONCAT22(DAT_00d1e4,v_fuel_avg);
    if (DAT_00d1ec != 1) {
      uVar6 = uVar6 + CONCAT22(DAT_00d1f0,DAT_00d1ee);
      DAT_00d1ee = (undefined2)uVar6;
      DAT_00d1f0 = (undefined2)(uVar6 >> 0x10);
      uVar7 = CONCAT22(DAT_00d1e4,v_fuel_avg);
      if (c_fuel_avg_samples <= DAT_00d1ec) {
        DAT_00d1ec = 0;
        uVar7 = lib_div_u32_u16_rnd_u32(DAT_00d1ee,DAT_00d1f0,c_fuel_avg_samples);
        uVar6 = CONCAT22(DAT_00d1f0,DAT_00d1ee);
        iVar2 = CONCAT22(DAT_00d1dc,v_fuel_total);
        iVar1 = CONCAT22(DAT_00d1e0,v_fuel_total_div256);
      }
    }
    if (((((DAT_00fda0 & 0x400) == 0) && ((DAT_00fda0 & 0x800) == 0)) &&
        ((DAT_00fda0 & 0x1000) == 0)) &&
       (((DAT_00fda0 & 0x2000) == 0 && ((DAT_00fdac & 0x20) == 0)))) {
      DAT_00fd46 = DAT_00fd46 & 0xfdff;
      goto LAB_0b691e;
    }
  }
  DAT_00fd46 = DAT_00fd46 | 0x200;
LAB_0b691e:
  DAT_00d1f0 = (undefined2)(uVar6 >> 0x10);
  DAT_00d1ee = (undefined2)uVar6;
  DAT_00d1dc = (undefined2)((uint)iVar2 >> 0x10);
  v_fuel_total = (undefined2)iVar2;
  DAT_00d1e4 = (undefined2)((uint)uVar7 >> 0x10);
  v_fuel_avg = (undefined2)uVar7;
  DAT_00d1e0 = (undefined2)((uint)iVar1 >> 0x10);
  v_fuel_total_div256 = (undefined2)iVar1;
  return;
}


/* ---- disassembly ----
0b67f2  mov [-r0],r9
0b67f4  mov [-r0],r8
0b67f6  jb 0xfd8a.0xb,0x0b67fe
0b67fa  jmpa cc_UC,0x0b68ee
0b67fe  LAB_0b67fe: mov r12,0xd1ea
0b6802  jmpr cc_EQ,0x0b680a
0b6804  add 0xd1ea,0xff1e
0b6808  jmpr cc_UC,0x0b680c
0b680a  LAB_0b680a: bclr 0xfd46.0x8
0b680c  LAB_0b680c: calls 0x09600e
0b6810  mov 0xd1e6,r4
0b6814  mov r12,#0x1344
0b6818  mov r13,#0x1c
0b681c  mov r14,0xe6fe
0b6820  calls 0x0a30b6
0b6824  mov r12,#0x832
0b6828  mov r13,#0x1f
0b682c  calls 0x0a31a0
0b6830  mov r8,r4
0b6832  mov r12,r8
0b6834  movbz r13,0x17b
0b6838  add r13,#0x80
0b683c  mov r14,#0x8
0b683e  calls 0x0a4b52
0b6842  mov r8,r4
0b6844  mov r12,0xd1e6
0b6848  mulu r12,r8
0b684a  mov r13,0xfe0c
0b684e  mov r12,0xfe0e
0b6852  mov r14,#0xbb
0b6856  calls 0x0a46ce
0b685a  mov r8,r4
0b685c  mov r9,r5
0b685e  jb 0xfd46.0x8,0x0b68dc
0b6862  add 0xd1da,r8
0b6866  addc 0xd1dc,r9
0b686a  mov r12,r8
0b686c  mov r13,r9
0b686e  mov r14,r13
0b6870  shr r12,#0x8
0b6872  shr r13,#0x8
0b6874  shl r14,#0x8
0b6876  or r12,r14
0b6878  add 0xd1de,r12
0b687c  addc 0xd1e0,r13
0b6880  sub 0xd1ec,0xff1e
0b6884  mov r12,0xd1ec
0b6888  cmp r12,#0x1
0b688a  jmpr cc_NE,0x0b6896
0b688c  mov 0xd1ee,r8
0b6890  mov 0xd1f0,r9
0b6894  jmpr cc_UC,0x0b68c4
0b6896  LAB_0b6896: add 0xd1ee,r8
0b689a  addc 0xd1f0,r9
0b689e  movbz r8,0x1b6
0b68a2  cmp r8,0xd1ec
0b68a6  jmpr cc_UGT,0x0b68c4
0b68a8  mov 0xd1ec,0xff1c
0b68ac  mov r12,0xd1ee
0b68b0  mov r13,0xd1f0
0b68b4  movbz r14,0x1b6
0b68b8  calls 0x0a46ce
0b68bc  mov 0xd1e2,r4
0b68c0  mov 0xd1e4,r5
0b68c4  LAB_0b68c4: jb 0xfda0.0xa,0x0b691c
0b68c8  jb 0xfda0.0xb,0x0b691c
0b68cc  jb 0xfda0.0xc,0x0b691c
0b68d0  jb 0xfda0.0xd,0x0b691c
0b68d4  jb 0xfdac.0x5,0x0b691c
0b68d8  bclr 0xfd46.0x9
0b68da  jmpr cc_UC,0x0b691e
0b68dc  LAB_0b68dc: mov 0xd1da,0xff1c
0b68e0  mov 0xd1dc,0xff1c
0b68e4  mov 0xd1de,0xff1c
0b68e8  mov 0xd1e0,0xff1c
0b68ec  jmpr cc_UC,0x0b691e
0b68ee  LAB_0b68ee: mov r8,#0x12c
0b68f2  mov 0xd1ea,r8
0b68f6  bset 0xfd46.0x8
0b68f8  mov 0xd1da,0xff1c
0b68fc  mov 0xd1dc,0xff1c
0b6900  mov 0xd1de,0xff1c
0b6904  mov 0xd1e0,0xff1c
0b6908  mov 0xd1ec,0xff1c
0b690c  mov 0xd1ee,0xff1c
0b6910  mov 0xd1f0,0xff1c
0b6914  mov 0xd1e2,0xff1c
0b6918  mov 0xd1e4,0xff1c
0b691c  LAB_0b691c: bset 0xfd46.0x9
0b691e  LAB_0b691e: mov r8,[r0+]
0b6920  mov r9,[r0+]
0b6922  rets
*/
