// can_tx_205_tq_status @ 0a52ee  (524 bytes)

/* CAN1 TX 0x205 (10 ms, 8B, table 0x912D0[2]): packs severe/minor PCM fault bits
   (0xFD3A/52/50/2C/F4/5C/2E + DTCs 0x92740/54), net torque 0xC8D4, min torque 0xD3A2, drive state
   0xE35B, and max torque */

void can_tx_205_tq_status(void)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  char cVar4;
  short sVar5;
  
  DAT_00c938 = 0;
  uVar1 = v_ign_flags_b;
  if (((((((uVar1 & 0x100) == 0) && (uVar1 = v_mon_flags_fd52, (uVar1 & 0x10) == 0)) &&
        (uVar1 = v_air_maf_fault_flags, (uVar1 & 0x100) == 0)) &&
       ((uVar1 = v_mon_flags_fd2c, (uVar1 & 0x40) == 0 &&
        (uVar1 = v_sys_cfg_flags, (uVar1 & 0x80) == 0)))) &&
      (uVar1 = v_mon_flags_fd5c, (uVar1 & 0x1000) == 0)) &&
     (uVar1 = v_thst_fpump_flags, (uVar1 & 0x100) == 0)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar1 = PSW;
  if ((uVar1 & 0x40) == 0) {
    if ((((((c_ac_tq_mode != '\0') || (uVar1 = v_tq_revlim_ac_flags, (uVar1 & 0x8000) == 0)) &&
          ((uVar1 = v_mon_flags_fd18, (uVar1 & 1) == 0 &&
           (((uVar1 = v_alt_ctrl_flags, (uVar1 & 0x200) == 0 &&
             (uVar1 = v_alt_ctrl_flags, (uVar1 & 0x100) == 0)) &&
            (uVar1 = v_diag_hist_flags, (uVar1 & 2) == 0)))))) &&
         ((uVar1 = v_sens_pwr_flags, (uVar1 & 0x1000) == 0 &&
          (uVar1 = v_sens_pwr_flags, (uVar1 & 0x2000) == 0)))) &&
        (uVar1 = v_misf_flags_b, (uVar1 & 8) == 0)) &&
       ((((uVar1 = v_misf_flags_b, (uVar1 & 0x20) == 0 &&
          (uVar1 = v_can_rx_flags_a, (uVar1 & 0x10) == 0)) &&
         ((uVar1 = DAT_00fd72, (uVar1 & 0x100) == 0 &&
          (((uVar1 = DAT_00fd78, (uVar1 & 2) == 0 &&
            (uVar1 = v_inj_cut_flags, (uVar1 & 0x1000) == 0)) &&
           (uVar1 = v_eng_state_flags, (uVar1 & 2) == 0)))))) &&
        (((uVar1 = v_mon_flags_fd5c, (uVar1 & 0x200) == 0 &&
          (uVar1 = v_vid_o2_flags, (uVar1 & 0x100) == 0)) &&
         ((uVar1 = DAT_00fdf8, (uVar1 & 0x80) == 0 &&
          (((uVar1 = v_ign_coil_fault_flags, (uVar1 & 0x400) == 0 &&
            (uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x800) == 0)) &&
           (uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x1000) == 0)))))))))) {
      uVar1 = PSW;
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
      uVar1 = PSW;
      if ((uVar1 & 0x40) == 0) {
        uVar1 = PSW;
        uVar2 = PSW;
        PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
        uVar1 = PSW;
        if ((uVar1 & 0x40) == 0) {
          uVar1 = PSW;
          PSW = uVar1 & 0xffbf;
          goto LAB_0a540c;
        }
      }
    }
  }
  else {
    bVar3 = DAT_00c938;
    DAT_00c938 = bVar3 | 0x20;
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
LAB_0a540c:
  uVar1 = PSW;
  if ((uVar1 & 0x40) != 0) {
    bVar3 = DAT_00c938;
    DAT_00c938 = bVar3 | 0x80;
  }
  sVar5 = DAT_00c8d4;
  sVar5 = (sVar5 >> 5) + 0x200;
  if (sVar5 < 0) {
    sVar5 = 0;
  }
  bVar3 = DAT_00c938;
  DAT_00c938 = bVar3 | (byte)((ushort)sVar5 >> 8) & 0x1f;
  DAT_00c939 = (char)sVar5;
  sVar5 = v_tq_min;
  sVar5 = (sVar5 >> 5) + 0x200;
  if (sVar5 < 0) {
    sVar5 = 0;
  }
  bVar3 = (byte)((ushort)sVar5 >> 8) & 0x1f;
  DAT_00c93a = bVar3;
  uVar1 = v_pedal_flags_a;
  if ((uVar1 & 0x80) != 0) {
    DAT_00c93a = bVar3 | 0x20;
  }
  uVar1 = v_eng_thst_flags;
  if (((uVar1 & 0x10) != 0) || (uVar1 = v_can_rx_flags_a, (uVar1 & 8) != 0)) {
    bVar3 = DAT_00c93a;
    DAT_00c93a = bVar3 | 0x40;
  }
  uVar1 = v_sys_cfg_flags;
  if ((uVar1 & 0x20) != 0) {
    bVar3 = DAT_00c93a;
    DAT_00c93a = bVar3 | 0x80;
  }
  DAT_00c93b = (char)sVar5;
  cVar4 = '\0';
  bVar3 = v_tq_coord_src;
  if (2 < bVar3) {
    if (bVar3 == 3) {
      cVar4 = '\x03';
    }
    else if (bVar3 == 4) {
      cVar4 = '\x04';
    }
    else if (bVar3 == 5) {
      cVar4 = '\x01';
    }
    else if (bVar3 == 6) {
      cVar4 = '\x02';
    }
  }
  DAT_00c93c = cVar4 << 5;
  DAT_00c93c = cVar4 << 5 | 2;
  DAT_00c93d = 0;
  DAT_00c93e = 0;
  uVar1 = v_tq_can_net_curr;
  sVar5 = (uVar1 >> 5) + 0x200;
  DAT_00c93e = (char)((ushort)sVar5 >> 8);
  DAT_00c93f = (char)sVar5;
  return;
}


/* ---- disassembly ----
0a52ee  mov [-r0],r9
0a52f0  mov [-r0],r6
0a52f2  movb 0xc938,0xff1c
0a52f6  jb 0xfd3a.0x8,0x0a5320
0a52fa  jmpr cc_UC,0x0a52fc
0a52fc  LAB_0a52fc: jb 0xfd52.0x4,0x0a5320
0a5300  jmpr cc_UC,0x0a5302
0a5302  LAB_0a5302: jb 0xfd50.0x8,0x0a5320
0a5306  jmpr cc_UC,0x0a5308
0a5308  LAB_0a5308: jb 0xfd2c.0x6,0x0a5320
0a530c  jmpr cc_UC,0x0a530e
0a530e  LAB_0a530e: jb 0xfdf4.0x7,0x0a5320
0a5312  jmpr cc_UC,0x0a5314
0a5314  LAB_0a5314: jb 0xfd5c.0xc,0x0a5320
0a5318  jmpr cc_UC,0x0a531a
0a531a  LAB_0a531a: jb 0xfd2e.0x8,0x0a5320
0a531e  jmpr cc_UC,0x0a5324
0a5320  LAB_0a5320: bset 0xff10.0x6
0a5322  jmpr cc_UC,0x0a5326
0a5324  LAB_0a5324: bclr 0xff10.0x6
0a5326  LAB_0a5326: bmov r9.0x1,0xff10.0x6
0a532a  jnb r9.0x1,0x0a5336
0a532e  movb RL4,#0x20
0a5332  orb 0xc938,RL4
0a5336  LAB_0a5336: jnb r9.0x1,0x0a533e
0a533a  jmpa cc_UC,0x0a5406
0a533e  LAB_0a533e: jmpr cc_UC,0x0a5340
0a5340  LAB_0a5340: movb RL4,0x2225
0a5344  cmpb RL4,#0x0
0a5346  jmpr cc_EQ,0x0a534a
0a5348  jmpr cc_UC,0x0a5354
0a534a  LAB_0a534a: jnb 0xfd14.0xf,0x0a5352
0a534e  jmpa cc_UC,0x0a5406
0a5352  LAB_0a5352: jmpr cc_UC,0x0a5354
0a5354  LAB_0a5354: jnb 0xfd18.0x0,0x0a535c
0a5358  jmpa cc_UC,0x0a5406
0a535c  LAB_0a535c: jmpr cc_UC,0x0a535e
0a535e  LAB_0a535e: jnb 0xfd1a.0x9,0x0a5366
0a5362  jmpa cc_UC,0x0a5406
0a5366  LAB_0a5366: jmpr cc_UC,0x0a5368
0a5368  LAB_0a5368: jnb 0xfd1a.0x8,0x0a5370
0a536c  jmpa cc_UC,0x0a5406
0a5370  LAB_0a5370: jmpr cc_UC,0x0a5372
0a5372  LAB_0a5372: jnb 0xfdf2.0x1,0x0a537a
0a5376  jmpa cc_UC,0x0a5406
0a537a  LAB_0a537a: jmpr cc_UC,0x0a537c
0a537c  LAB_0a537c: jb 0xfd86.0xc,0x0a5406
0a5380  jmpr cc_UC,0x0a5382
0a5382  LAB_0a5382: jb 0xfd86.0xd,0x0a5406
0a5386  jmpr cc_UC,0x0a5388
0a5388  LAB_0a5388: jb 0xfd56.0x3,0x0a5406
0a538c  jmpr cc_UC,0x0a538e
0a538e  LAB_0a538e: jb 0xfd56.0x5,0x0a5406
0a5392  jmpr cc_UC,0x0a5394
0a5394  LAB_0a5394: mov r4,0xc946
0a5398  jb r4.0x4,0x0a5406
0a539c  jmpr cc_UC,0x0a539e
0a539e  LAB_0a539e: jb 0xfd72.0x8,0x0a5406
0a53a2  jmpr cc_UC,0x0a53a4
0a53a4  LAB_0a53a4: jb 0xfd78.0x1,0x0a5406
0a53a8  jmpr cc_UC,0x0a53aa
0a53aa  LAB_0a53aa: jb 0xfd3e.0xc,0x0a5406
0a53ae  jmpr cc_UC,0x0a53b0
0a53b0  LAB_0a53b0: jb 0xfd30.0x1,0x0a5406
0a53b4  jmpr cc_UC,0x0a53b6
0a53b6  LAB_0a53b6: jb 0xfd5c.0x9,0x0a5406
0a53ba  jmpr cc_UC,0x0a53bc
0a53bc  LAB_0a53bc: jb 0xfd88.0x8,0x0a5406
0a53c0  jmpr cc_UC,0x0a53c2
0a53c2  LAB_0a53c2: jb 0xfdf8.0x7,0x0a5406
0a53c6  jmpr cc_UC,0x0a53c8
0a53c8  LAB_0a53c8: jb 0xfdf6.0xa,0x0a5406
0a53cc  jmpr cc_UC,0x0a53ce
0a53ce  LAB_0a53ce: jb 0xfd5e.0xb,0x0a5406
0a53d2  jmpr cc_UC,0x0a53d4
0a53d4  LAB_0a53d4: jb 0xfd5e.0xc,0x0a5406
0a53d8  jmpr cc_UC,0x0a53da
0a53da  LAB_0a53da: mov r4,0x6740
0a53de  mov r5,[r4]
0a53e0  shr r5,#0x8
0a53e2  and r5,#0x1
0a53e4  cmp r5,#0x0
0a53e6  bmovn 0xff10.0x6,0xff10.0x3
0a53ea  jb 0xff10.0x6,0x0a5406
0a53ee  jmpr cc_UC,0x0a53f0
0a53f0  LAB_0a53f0: mov r4,0x6754
0a53f4  mov r5,[r4]
0a53f6  shr r5,#0x8
0a53f8  and r5,#0x1
0a53fa  cmp r5,#0x0
0a53fc  bmovn 0xff10.0x6,0xff10.0x3
0a5400  jb 0xff10.0x6,0x0a5406
0a5404  jmpr cc_UC,0x0a540a
0a5406  LAB_0a5406: bset 0xff10.0x6
0a5408  jmpr cc_UC,0x0a540c
0a540a  LAB_0a540a: bclr 0xff10.0x6
0a540c  LAB_0a540c: bmov r9.0x0,0xff10.0x6
0a5410  jnb r9.0x0,0x0a541c
0a5414  movb RL4,#0x80
0a5418  orb 0xc938,RL4
0a541c  LAB_0a541c: mov r13,0xc8d4
0a5420  ashr r13,#0x5
0a5422  add r13,#0x200
0a5426  cmp r13,#0x0
0a5428  jmpr cc_SGE,0x0a5430
0a542a  jmpr cc_UC,0x0a542c
0a542c  LAB_0a542c: mov r12,#0x0
0a542e  jmpr cc_UC,0x0a5432
0a5430  LAB_0a5430: mov r12,r13
0a5432  LAB_0a5432: mov r4,r12
0a5434  shr r4,#0x8
0a5436  and r4,#0x1f
0a543a  orb 0xc938,RL4
0a543e  mov r4,r12
0a5440  movb 0xc939,RL4
0a5444  mov r13,0xd3a2
0a5448  ashr r13,#0x5
0a544a  add r13,#0x200
0a544e  cmp r13,#0x0
0a5450  jmpr cc_SGE,0x0a5458
0a5452  jmpr cc_UC,0x0a5454
0a5454  LAB_0a5454: mov r12,#0x0
0a5456  jmpr cc_UC,0x0a545a
0a5458  LAB_0a5458: mov r12,r13
0a545a  LAB_0a545a: mov r4,r12
0a545c  shr r4,#0x8
0a545e  and r4,#0x1f
0a5462  movb 0xc93a,RL4
0a5466  jnb 0xfd60.0x7,0x0a5472
0a546a  orb RL4,#0x20
0a546e  movb 0xc93a,RL4
0a5472  LAB_0a5472: jb 0xfd1e.0x4,0x0a547e
0a5476  mov r4,0xc946
0a547a  jnb r4.0x3,0x0a5486
0a547e  LAB_0a547e: movb RL4,#0x40
0a5482  orb 0xc93a,RL4
0a5486  LAB_0a5486: jnb 0xfdf4.0x5,0x0a5492
0a548a  movb RL4,#0x80
0a548e  orb 0xc93a,RL4
0a5492  LAB_0a5492: mov r4,r12
0a5494  movb 0xc93b,RL4
0a5498  movb RL6,#0x0
0a549a  movb RL5,0xe35b
0a549e  cmpb RL5,#0x3
0a54a0  jmpr cc_C,0x0a54c2
0a54a2  cmpb RL5,#0x3
0a54a4  jmpr cc_EQ,0x0a54bc
0a54a6  cmpb RL5,#0x4
0a54a8  jmpr cc_EQ,0x0a54c0
0a54aa  cmpb RL5,#0x5
0a54ac  jmpr cc_EQ,0x0a54b4
0a54ae  cmpb RL5,#0x6
0a54b0  jmpr cc_EQ,0x0a54b8
0a54b2  jmpr cc_UC,0x0a54c2
0a54b4  LAB_0a54b4: movb RL6,#0x1
0a54b6  jmpr cc_UC,0x0a54c2
0a54b8  LAB_0a54b8: movb RL6,#0x2
0a54ba  jmpr cc_UC,0x0a54c2
0a54bc  LAB_0a54bc: movb RL6,#0x3
0a54be  jmpr cc_UC,0x0a54c2
0a54c0  LAB_0a54c0: movb RL6,#0x4
0a54c2  LAB_0a54c2: movbz r4,RL6
0a54c4  shl r4,#0x5
0a54c6  movb 0xc93c,RL4
0a54ca  orb RL4,#0x2
0a54cc  movb 0xc93c,RL4
0a54d0  movb 0xc93d,0xff1c
0a54d4  movb 0xc93e,0xff1c
0a54d8  mov r12,0xd466
0a54dc  shr r12,#0x5
0a54de  add r12,#0x200
0a54e2  mov r4,r12
0a54e4  shr r4,#0x8
0a54e6  and r4,#0x1f
0a54ea  movb 0xc93e,RL4
0a54ee  mov r5,r12
0a54f0  movb 0xc93f,RL5
0a54f4  mov r6,[r0+]
0a54f6  mov r9,[r0+]
0a54f8  rets
*/
