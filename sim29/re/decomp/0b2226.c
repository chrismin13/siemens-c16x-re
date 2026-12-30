// obd_timers_dist_1s @ 0b2226  (434 bytes)

/* 1 s OBD-II counter task: integrate engine-run minutes 0xC818, MIL-on minutes 0xC816, and odometer
   deltas 0xC7FE/0xC800/0xC802/0xC804 */

short obd_timers_dist_1s(void)

{
  bool bVar1;
  short sVar2;
  undefined2 uVar3;
  char cVar4;
  byte bVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  short sVar9;
  ushort uVar10;
  short sVar11;
  undefined4 uVar12;
  
  bVar5 = DAT_00c825;
  if (bVar5 < 0x3b) {
    cVar4 = DAT_00c825;
    DAT_00c825 = cVar4 + '\x01';
  }
  else {
    sVar11 = v_obd_time_clr_min;
    if (sVar11 != -1) {
      v_obd_time_clr_min = sVar11 + 1;
    }
    DAT_00c825 = 0;
  }
  cVar4 = v_obd_mil_req;
  if (cVar4 != '\0') {
    bVar5 = DAT_00c3e9;
    if (bVar5 < 0x3b) {
      cVar4 = DAT_00c3e9;
      DAT_00c3e9 = cVar4 + '\x01';
    }
    else {
      sVar11 = v_obd_time_mil_min;
      if (sVar11 != -1) {
        v_obd_time_mil_min = sVar11 + 1;
      }
      DAT_00c3e9 = 0;
    }
  }
  uVar3 = v_odo_total_lo;
  uVar3 = v_odo_total_hi;
  uVar12 = lib_rt_div_u32();
  uVar10 = (ushort)((uint)uVar12 >> 0x10);
  DAT_00c826 = (short)uVar12;
  DAT_00c828 = uVar10;
  cVar4 = v_obd_mil_req;
  if (cVar4 != '\0') {
    uVar8 = DAT_00c826;
    uVar6 = DAT_00c806;
    uVar7 = DAT_00c808;
    if (uVar10 - uVar7 == (ushort)(uVar8 < uVar6) && uVar8 == uVar6 ||
        (uVar10 < uVar7 || uVar10 == uVar7 && uVar8 < uVar6)) {
      v_obd_dist_mil = 0;
    }
    else {
      uVar6 = DAT_00c826;
      sVar2 = DAT_00c828;
      uVar10 = DAT_00c806;
      sVar11 = DAT_00c808;
      if (sVar2 - sVar11 == (ushort)(uVar6 < uVar10) && uVar6 - uVar10 != -1) {
        sVar2 = DAT_00c826;
        sVar11 = DAT_00c806;
        v_obd_dist_mil = sVar2 - sVar11;
      }
      else {
        v_obd_dist_mil = 0xffff;
      }
    }
  }
  cVar4 = v_obd_wrench_req;
  if (cVar4 != '\0') {
    uVar7 = DAT_00c826;
    uVar8 = DAT_00c828;
    uVar10 = DAT_00c80a;
    uVar6 = DAT_00c80c;
    if (uVar8 - uVar6 == (ushort)(uVar7 < uVar10) && uVar7 == uVar10 ||
        (uVar8 < uVar6 || uVar8 == uVar6 && uVar7 < uVar10)) {
      v_obd_dist_since_clr = 0;
    }
    else {
      uVar6 = DAT_00c826;
      sVar2 = DAT_00c828;
      uVar10 = DAT_00c80a;
      sVar11 = DAT_00c80c;
      if (sVar2 - sVar11 == (ushort)(uVar6 < uVar10) && uVar6 - uVar10 != -1) {
        sVar2 = DAT_00c826;
        sVar11 = DAT_00c80a;
        v_obd_dist_since_clr = sVar2 - sVar11;
      }
      else {
        v_obd_dist_since_clr = 0xffff;
      }
    }
  }
  cVar4 = v_obd_limp_lamp_req;
  if (cVar4 != '\0') {
    uVar7 = DAT_00c826;
    uVar8 = DAT_00c828;
    uVar10 = DAT_00c80e;
    uVar6 = DAT_00c810;
    if (uVar8 - uVar6 == (ushort)(uVar7 < uVar10) && uVar7 == uVar10 ||
        (uVar8 < uVar6 || uVar8 == uVar6 && uVar7 < uVar10)) {
      DAT_00c802 = 0;
    }
    else {
      uVar6 = DAT_00c826;
      sVar2 = DAT_00c828;
      uVar10 = DAT_00c80e;
      sVar11 = DAT_00c810;
      if (sVar2 - sVar11 == (ushort)(uVar6 < uVar10) && uVar6 - uVar10 != -1) {
        sVar2 = DAT_00c826;
        sVar11 = DAT_00c80e;
        DAT_00c802 = sVar2 - sVar11;
      }
      else {
        DAT_00c802 = 0xffff;
      }
    }
  }
  uVar7 = DAT_00c826;
  uVar8 = DAT_00c828;
  uVar10 = DAT_00c812;
  uVar6 = DAT_00c814;
  sVar11 = (uVar8 - uVar6) - (ushort)(uVar7 < uVar10);
  if (sVar11 == 0 && uVar7 == uVar10 || (uVar8 < uVar6 || uVar8 == uVar6 && uVar7 < uVar10)) {
    DAT_00c804 = 0;
  }
  else {
    uVar6 = DAT_00c826;
    sVar2 = DAT_00c828;
    uVar10 = DAT_00c812;
    sVar11 = DAT_00c814;
    sVar2 = (sVar2 - sVar11) - (ushort)(uVar6 < uVar10);
    bVar1 = uVar6 - uVar10 != -1;
    sVar11 = sVar2 - (ushort)bVar1;
    if (sVar2 == 0 && bVar1) {
      sVar9 = DAT_00c826;
      sVar2 = DAT_00c812;
      DAT_00c804 = sVar9 - sVar2;
    }
    else {
      DAT_00c804 = 0xffff;
    }
  }
  bVar5 = DAT_00c824;
  if (8 < bVar5) {
    DAT_00c81e = 0;
    DAT_00c820 = 0;
    DAT_00c821 = 0;
    v_obd_readiness_a = 0;
    v_obd_readiness_b = 0;
    sVar11 = obd_hook_stub_0b15a2();
    DAT_00c824 = 0;
    return sVar11;
  }
  cVar4 = DAT_00c824;
  DAT_00c824 = cVar4 + '\x01';
  return sVar11;
}


/* ---- disassembly ----
0b2226  movb RL4,0xc825
0b222a  cmpb RL4,#0x3b
0b222e  jmpr cc_C,0x0b2246
0b2230  mov r4,0xc818
0b2234  cmp r4,#0xffff
0b2238  jmpr cc_NC,0x0b2240
0b223a  add r4,#0x1
0b223c  mov 0xc818,r4
0b2240  LAB_0b2240: movb 0xc825,0xff1c
0b2244  jmpr cc_UC,0x0b224a
0b2246  LAB_0b2246: subb 0xc825,0xff1e
0b224a  LAB_0b224a: movb RL4,0xc3d3
0b224e  cmpb RL4,#0x0
0b2250  jmpr cc_EQ,0x0b2276
0b2252  movb RL5,0xc3e9
0b2256  cmpb RL5,#0x3b
0b225a  jmpr cc_C,0x0b2272
0b225c  mov r4,0xc816
0b2260  cmp r4,#0xffff
0b2264  jmpr cc_NC,0x0b226c
0b2266  add r4,#0x1
0b2268  mov 0xc816,r4
0b226c  LAB_0b226c: movb 0xc3e9,0xff1c
0b2270  jmpr cc_UC,0x0b2276
0b2272  LAB_0b2272: subb 0xc3e9,0xff1e
0b2276  LAB_0b2276: mov r4,0xc2b8
0b227a  mov r5,0xc2ba
0b227e  mov r10,#0xa
0b2280  mov r11,#0x0
0b2282  calls 0x0df670
0b2286  mov 0xc826,r4
0b228a  mov 0xc828,r5
0b228e  movb RL4,0xc3d3
0b2292  cmpb RL4,#0x0
0b2294  jmpr cc_EQ,0x0b22d4
0b2296  mov r4,0xc826
0b229a  sub r4,0xc806
0b229e  subc r5,0xc808
0b22a2  jmpr cc_ULE,0x0b22d0
0b22a4  mov r4,0xc826
0b22a8  mov r5,0xc828
0b22ac  sub r4,0xc806
0b22b0  subc r5,0xc808
0b22b4  sub r4,#0xffff
0b22b8  subc r5,#0x0
0b22ba  jmpr cc_NC,0x0b22ca
0b22bc  mov r4,0xc826
0b22c0  sub r4,0xc806
0b22c4  mov 0xc7fe,r4
0b22c8  jmpr cc_UC,0x0b22d4
0b22ca  LAB_0b22ca: mov 0xc7fe,0xff1e
0b22ce  jmpr cc_UC,0x0b22d4
0b22d0  LAB_0b22d0: mov 0xc7fe,0xff1c
0b22d4  LAB_0b22d4: movb RL4,0xc3d4
0b22d8  cmpb RL4,#0x0
0b22da  jmpr cc_EQ,0x0b231e
0b22dc  mov r4,0xc826
0b22e0  mov r5,0xc828
0b22e4  sub r4,0xc80a
0b22e8  subc r5,0xc80c
0b22ec  jmpr cc_ULE,0x0b231a
0b22ee  mov r4,0xc826
0b22f2  mov r5,0xc828
0b22f6  sub r4,0xc80a
0b22fa  subc r5,0xc80c
0b22fe  sub r4,#0xffff
0b2302  subc r5,#0x0
0b2304  jmpr cc_NC,0x0b2314
0b2306  mov r4,0xc826
0b230a  sub r4,0xc80a
0b230e  mov 0xc800,r4
0b2312  jmpr cc_UC,0x0b231e
0b2314  LAB_0b2314: mov 0xc800,0xff1e
0b2318  jmpr cc_UC,0x0b231e
0b231a  LAB_0b231a: mov 0xc800,0xff1c
0b231e  LAB_0b231e: movb RL4,0xc3d5
0b2322  cmpb RL4,#0x0
0b2324  jmpr cc_EQ,0x0b2368
0b2326  mov r4,0xc826
0b232a  mov r5,0xc828
0b232e  sub r4,0xc80e
0b2332  subc r5,0xc810
0b2336  jmpr cc_ULE,0x0b2364
0b2338  mov r4,0xc826
0b233c  mov r5,0xc828
0b2340  sub r4,0xc80e
0b2344  subc r5,0xc810
0b2348  sub r4,#0xffff
0b234c  subc r5,#0x0
0b234e  jmpr cc_NC,0x0b235e
0b2350  mov r4,0xc826
0b2354  sub r4,0xc80e
0b2358  mov 0xc802,r4
0b235c  jmpr cc_UC,0x0b2368
0b235e  LAB_0b235e: mov 0xc802,0xff1e
0b2362  jmpr cc_UC,0x0b2368
0b2364  LAB_0b2364: mov 0xc802,0xff1c
0b2368  LAB_0b2368: mov r4,0xc826
0b236c  mov r5,0xc828
0b2370  sub r4,0xc812
0b2374  subc r5,0xc814
0b2378  jmpr cc_ULE,0x0b23a6
0b237a  mov r4,0xc826
0b237e  mov r5,0xc828
0b2382  sub r4,0xc812
0b2386  subc r5,0xc814
0b238a  sub r4,#0xffff
0b238e  subc r5,#0x0
0b2390  jmpr cc_NC,0x0b23a0
0b2392  mov r4,0xc826
0b2396  sub r4,0xc812
0b239a  mov 0xc804,r4
0b239e  jmpr cc_UC,0x0b23aa
0b23a0  LAB_0b23a0: mov 0xc804,0xff1e
0b23a4  jmpr cc_UC,0x0b23aa
0b23a6  LAB_0b23a6: mov 0xc804,0xff1c
0b23aa  LAB_0b23aa: movb RL4,0xc824
0b23ae  cmpb RL4,#0x9
0b23b2  jmpr cc_C,0x0b23d2
0b23b4  mov 0xc81e,0xff1c
0b23b8  movb 0xc820,0xff1c
0b23bc  movb 0xc821,0xff1c
0b23c0  movb 0xc822,0xff1c
0b23c4  movb 0xc823,0xff1c
0b23c8  calls 0x0b15a2
0b23cc  movb 0xc824,0xff1c
0b23d0  rets
0b23d2  LAB_0b23d2: subb 0xc824,0xff1e
0b23d6  rets
*/
