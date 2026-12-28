// cool_fan_output @ 0b663c  (424 bytes)

/* called by 0b623a: steps fan stage 0xC805 toward request 0xC808 (one stage per 70309 s, delayed on
   A/T down-step via 7030f), drives relay bits FDCC/FDCA.11, FDD2/FDD0.6, FDCC/FDCA.13 or PWM 0xF728
   (FD76.9) */

void cool_fan_output(void)

{
  bool bVar1;
  
  if (v_fan_stage_max < v_fan_stage_req) {
    if (((v_fan_stage_req != v_fan_stage) && ((v_obd_mon_inhibit & 0x8000) == 0)) &&
       ((DAT_00fd46 & 1) == 0)) {
      v_fan_stage = v_fan_stage_req;
      DAT_00fd46 = DAT_00fd46 | 8;
      v_obd_mon_inhibit = v_obd_mon_inhibit | 0x8000;
      DAT_00f67a = (ushort)c_fan_step_time;
    }
    goto LAB_0b6740;
  }
  if ((DAT_00fd46 & 8) == 0) {
    bVar1 = false;
    if (((v_fan_stage_step != v_fan_stage) && ((v_obd_mon_inhibit & 0x8000) == 0)) &&
       ((DAT_00fd46 & 1) == 0)) {
      if (v_fan_stage < v_fan_stage_step) {
        v_fan_stage = v_fan_stage + 1;
      }
      else {
        v_fan_stage = v_fan_stage - 1;
      }
      bVar1 = true;
      DAT_00f67a = (ushort)c_fan_step_time;
    }
    if (((((v_trans_mode != '\x02') || (v_fan_stage_step <= v_fan_stage_req)) ||
         ((DAT_00fd30 & 4) == 0)) &&
        ((v_fan_stage_step != v_fan_stage_req && ((v_obd_mon_inhibit & 0x8000) == 0)))) &&
       ((DAT_00fd46 & 1) == 0)) {
      if (v_fan_stage_step < v_fan_stage_req) {
        v_fan_stage_step = v_fan_stage_step + 1;
      }
      else {
        v_fan_stage_step = v_fan_stage_step - 1;
      }
      if (v_trans_mode == '\x02') {
        DAT_00c80f = c_fan_at_step_delay;
      }
    }
    if (bVar1) {
      v_obd_mon_inhibit = v_obd_mon_inhibit | 0x8000;
    }
    goto LAB_0b6740;
  }
  if (v_fan_stage_req == 0) {
    if (((v_obd_mon_inhibit & 0x8000) == 0) && ((DAT_00fd46 & 1) == 0)) {
      v_fan_stage = 0;
      v_fan_stage_step = 0;
      goto LAB_0b6702;
    }
  }
  else if (((v_obd_mon_inhibit & 0x8000) == 0) && ((DAT_00fd46 & 1) == 0)) {
    v_fan_stage = 1;
    v_fan_stage_step = 1;
LAB_0b6702:
    DAT_00fd46 = DAT_00fd46 & 0xfff7;
    v_obd_mon_inhibit = v_obd_mon_inhibit | 0x8000;
    DAT_00f67a = (ushort)c_fan_step_time;
  }
  if (v_trans_mode == '\x02') {
    DAT_00c80f = c_fan_at_step_delay;
  }
LAB_0b6740:
  if (((DAT_00fd46 & 2) == 0) && (v_fan_stage != 0)) {
    v_fan_out_bits = 0xf;
  }
  else {
    v_fan_out_bits = (&v_fan_stage_tab)[(uint3)v_fan_stage * 2];
  }
  if (((v_fan_out_bits & 1) == 0) || ((DAT_00fd46 & 0x10) != 0)) {
    if ((DAT_00fd76 & 0x200) == 0) {
      DAT_00fdcc = DAT_00fdcc & 0xf7ff;
      v_odrvA_out = v_odrvA_out & 0xf7ff;
    }
    else {
      DAT_00f728 = (undefined2)((uint)DAT_00f726 * 0x41 >> 0x10);
    }
  }
  else if ((DAT_00fd76 & 0x200) == 0) {
    DAT_00fdcc = DAT_00fdcc | 0x800;
    v_odrvA_out = v_odrvA_out | 0x800;
  }
  else {
    DAT_00f728 = (undefined2)((uint)DAT_00f726 * 0xffbd >> 0x10);
  }
  if (((v_fan_out_bits & 2) == 0) || ((DAT_00fd46 & 0x20) != 0)) {
    DAT_00fdd2 = DAT_00fdd2 & 0xffbf;
    v_odrvB_out = v_odrvB_out & 0xffbf;
  }
  else {
    DAT_00fdd2 = DAT_00fdd2 | 0x40;
    v_odrvB_out = v_odrvB_out | 0x40;
  }
  if (((v_fan_out_bits & 4) == 0) || ((DAT_00fd46 & 0x40) != 0)) {
    DAT_00fdcc = DAT_00fdcc & 0xdfff;
    v_odrvA_out = v_odrvA_out & 0xdfff;
  }
  else {
    DAT_00fdcc = DAT_00fdcc | 0x2000;
    v_odrvA_out = v_odrvA_out | 0x2000;
  }
  if (v_fan_stage != 0) {
    v_fan_out_bits = (byte)(1 << (ushort)(byte)(v_fan_stage + 3)) | v_fan_out_bits;
  }
  return;
}


/* ---- disassembly ----
0b663c  mov [-r0],r6
0b663e  movb RL1,0xc808
0b6642  cmpb RL1,0xcbc1
0b6646  jmpa cc_UGT,0x0b671e
0b664a  jb 0xfd46.0x3,0x0b66d4
0b664e  movb RL1,#0x0
0b6650  movb RL2,0xc80c
0b6654  cmpb RL2,0xc805
0b6658  jmpr cc_EQ,0x0b667c
0b665a  jb 0xfd44.0xf,0x0b667c
0b665e  jb 0xfd46.0x0,0x0b667c
0b6662  cmpb RL2,0xc805
0b6666  jmpr cc_ULE,0x0b666e
0b6668  subb 0xc805,0xff1e
0b666c  jmpr cc_UC,0x0b6672
0b666e  LAB_0b666e: addb 0xc805,0xff1e
0b6672  LAB_0b6672: movb RL1,#0x1
0b6674  movbz r12,0x309
0b6678  mov 0xf67a,r12
0b667c  LAB_0b667c: movb RL6,0xcbba
0b6680  cmpb RL6,#0x2
0b6682  jmpr cc_NE,0x0b6692
0b6684  movb RL2,0xc808
0b6688  cmpb RL2,0xc80c
0b668c  jmpr cc_NC,0x0b6692
0b668e  jb 0xfd30.0x2,0x0b66c8
0b6692  LAB_0b6692: movb RL6,0xc80c
0b6696  cmpb RL6,0xc808
0b669a  jmpr cc_EQ,0x0b66c8
0b669c  jb 0xfd44.0xf,0x0b66c8
0b66a0  jb 0xfd46.0x0,0x0b66c8
0b66a4  movb RL2,0xc808
0b66a8  cmpb RL2,0xc80c
0b66ac  jmpr cc_ULE,0x0b66b4
0b66ae  subb 0xc80c,0xff1e
0b66b2  jmpr cc_UC,0x0b66b8
0b66b4  LAB_0b66b4: addb 0xc80c,0xff1e
0b66b8  LAB_0b66b8: movb RL6,0xcbba
0b66bc  cmpb RL6,#0x2
0b66be  jmpr cc_NE,0x0b66c8
0b66c0  movb RL2,0x30f
0b66c4  movb 0xc80f,RL2
0b66c8  LAB_0b66c8: cmpb RL1,#0x0
0b66ca  jmpa cc_EQ,0x0b6740
0b66ce  bset 0xfd44.0xf
0b66d0  jmpa cc_UC,0x0b6740
0b66d4  LAB_0b66d4: movb RL6,0xc808
0b66d8  jmpr cc_NE,0x0b66ee
0b66da  jb 0xfd44.0xf,0x0b670c
0b66de  jb 0xfd46.0x0,0x0b670c
0b66e2  movb 0xc805,0xff1c
0b66e6  bclr 0xfd46.0x3
0b66e8  movb 0xc80c,0xff1c
0b66ec  jmpr cc_UC,0x0b6702
0b66ee  LAB_0b66ee: jb 0xfd44.0xf,0x0b670c
0b66f2  jb 0xfd46.0x0,0x0b670c
0b66f6  movb RL6,#0x1
0b66f8  movb 0xc805,RL6
0b66fc  bclr 0xfd46.0x3
0b66fe  movb 0xc80c,RL6
0b6702  LAB_0b6702: bset 0xfd44.0xf
0b6704  movbz r12,0x309
0b6708  mov 0xf67a,r12
0b670c  LAB_0b670c: movb RL6,0xcbba
0b6710  cmpb RL6,#0x2
0b6712  jmpr cc_NE,0x0b6740
0b6714  movb RL1,0x30f
0b6718  movb 0xc80f,RL1
0b671c  jmpr cc_UC,0x0b6740
0b671e  LAB_0b671e: movb RL6,0xc808
0b6722  cmpb RL6,0xc805
0b6726  jmpr cc_EQ,0x0b6740
0b6728  jb 0xfd44.0xf,0x0b6740
0b672c  jb 0xfd46.0x0,0x0b6740
0b6730  movb 0xc805,RL6
0b6734  bset 0xfd46.0x3
0b6736  bset 0xfd44.0xf
0b6738  movbz r12,0x309
0b673c  mov 0xf67a,r12
0b6740  LAB_0b6740: jb 0xfd46.0x1,0x0b674e
0b6744  movb RL6,0xc805
0b6748  jmpr cc_EQ,0x0b674e
0b674a  movb RL6,#0xf
0b674c  jmpr cc_UC,0x0b6758
0b674e  LAB_0b674e: movbz r12,0xc805
0b6752  shl r12,#0x1
0b6754  movb RL6,[r12+#0xe680]
0b6758  LAB_0b6758: jnb r6.0x0,0x0b6782
0b675c  jb 0xfd46.0x4,0x0b6782
0b6760  jnb 0xfd76.0x9,0x0b677c
0b6764  mov r12,0xf726
0b6768  mov r14,#0xffbd
0b676c  mulu r12,r14
0b676e  mov r12,0xfe0c
0b6772  mov r13,0xff1c
0b6776  mov 0xf728,r12
0b677a  jmpr cc_UC,0x0b67a2
0b677c  LAB_0b677c: bset 0xfdcc.0xb
0b677e  bset 0xfdca.0xb
0b6780  jmpr cc_UC,0x0b67a2
0b6782  LAB_0b6782: jnb 0xfd76.0x9,0x0b679e
0b6786  mov r12,0xf726
0b678a  mov r14,#0x41
0b678e  mulu r12,r14
0b6790  mov r12,0xfe0c
0b6794  mov r13,0xff1c
0b6798  mov 0xf728,r12
0b679c  jmpr cc_UC,0x0b67a2
0b679e  LAB_0b679e: bclr 0xfdcc.0xb
0b67a0  bclr 0xfdca.0xb
0b67a2  LAB_0b67a2: jnb r6.0x1,0x0b67b0
0b67a6  jb 0xfd46.0x5,0x0b67b0
0b67aa  bset 0xfdd2.0x6
0b67ac  bset 0xfdd0.0x6
0b67ae  jmpr cc_UC,0x0b67b4
0b67b0  LAB_0b67b0: bclr 0xfdd2.0x6
0b67b2  bclr 0xfdd0.0x6
0b67b4  LAB_0b67b4: jnb r6.0x2,0x0b67c2
0b67b8  jb 0xfd46.0x6,0x0b67c2
0b67bc  bset 0xfdcc.0xd
0b67be  bset 0xfdca.0xd
0b67c0  jmpr cc_UC,0x0b67c6
0b67c2  LAB_0b67c2: bclr 0xfdcc.0xd
0b67c4  bclr 0xfdca.0xd
0b67c6  LAB_0b67c6: movb RL1,0xc805
0b67ca  jmpr cc_EQ,0x0b67dc
0b67cc  addb RL1,#0x3
0b67ce  movbz r12,RL1
0b67d0  mov r1,#0x1
0b67d2  shl r1,r12
0b67d4  orb RL1,RL6
0b67d6  movb 0xc806,RL1
0b67da  jmpr cc_UC,0x0b67e0
0b67dc  LAB_0b67dc: movb 0xc806,RL6
0b67e0  LAB_0b67e0: mov r6,[r0+]
0b67e2  rets
*/
