// lam_o2_up_sample_task @ 0c75fe  (674 bytes)

/* 10 ms (0c4a30, 674B): samples upstream O2 ADC ch10 (0xD4F4 & 0x3FF), maintains 6-sample slope
   ring 0xCEC6[0..5] and rich/lean voltage envelopes [0xCE28+0x90/+0x92] */

void lam_o2_up_sample_task(void)

{
  ushort *puVar1;
  short sVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  byte bVar7;
  
  sVar2 = v_lam_bank_ptr;
  uVar5 = DAT_00fda4;
  if ((uVar5 & 0x10) == 0) {
    uVar5 = DAT_00d4f4;
    *(ushort *)((uint3)(sVar2 + 0x84U & 0x3fff) + 0xf0000) = uVar5 & 0x3ff;
  }
  uVar5 = v_eng_state_flags;
  if (((uVar5 & 0x100) == 0) && (uVar5 = v_eng_state_flags, (uVar5 & 0x8000) != 0)) {
    uVar5 = v_lam_flags_a;
    if ((uVar5 & 0x100) == 0) {
      uVar5 = v_lam_flags_b;
      if ((uVar5 & 0x4000) == 0) {
        sVar3 = lib_sub_u16_sat_s16(*(undefined2 *)((uint3)(sVar2 + 0x84U & 0x3fff) + 0xf0000),
                                    *(undefined2 *)((uint3)(sVar2 + 0x9cU & 0x3fff) + 0xf0000));
        DAT_00d044 = sVar3 << 6;
        *(undefined2 *)((uint3)(sVar2 + 0x9cU & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(sVar2 + 0x84U & 0x3fff) + 0xf0000);
      }
      else {
        bVar7 = 0;
        do {
          *(undefined2 *)((uint3)(sVar2 + 0x9e + (ushort)bVar7 * 2 & 0x3fff) + 0xf0000) = 0;
          bVar7 = bVar7 + 1;
        } while (bVar7 < 6);
        DAT_00d044 = 0x8000;
        *(undefined2 *)((uint3)(sVar2 + 0x9cU & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(sVar2 + 0x84U & 0x3fff) + 0xf0000);
        uVar5 = v_lam_flags_b;
        v_lam_flags_b = uVar5 & 0xbfff;
        uVar5 = v_lam_sw_flags;
        v_lam_sw_flags = uVar5 | 0x8000;
        *(undefined1 *)((uint3)(sVar2 + 0xacU & 0x3fff) + 0xf0000) = 0;
        *(undefined2 *)((uint3)(sVar2 + 0xaaU & 0x3fff) + 0xf0000) = 0;
      }
      uVar5 = sVar2 + 0xac;
      if (5 < *(byte *)((uint3)(uVar5 & 0x3fff) + 0xf0000)) {
        uVar6 = v_lam_sw_flags;
        v_lam_sw_flags = uVar6 | 0x8000;
        *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0xf0000) = 0;
      }
      uVar6 = v_lam_sw_flags;
      if ((uVar6 & 0x8000) != 0) {
        *(short *)((uint3)(sVar2 + 0xaaU & 0x3fff) + 0xf0000) =
             *(short *)((uint3)(sVar2 + 0xaaU & 0x3fff) + 0xf0000) -
             *(short *)(sVar2 + 0x9e + (ushort)*(byte *)((uint3)(uVar5 & 0x3fff) + 0xf0000) * 2);
      }
      uVar4 = DAT_00d044;
      *(undefined2 *)
       ((uint3)(sVar2 + 0x9e + (ushort)*(byte *)((uint3)(uVar5 & 0x3fff) + 0xf0000) * 2 & 0x3fff) +
       0xf0000) = uVar4;
      uVar5 = sVar2 + 0xaa;
      uVar4 = DAT_00d044;
      uVar4 = lib_add_sat_s16(*(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0xf0000),uVar4);
      *(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0xf0000) = uVar4;
      uVar6 = v_lam_sw_flags;
      if ((uVar6 & 0x8000) != 0) {
        *(short *)((uint3)(sVar2 + 0x96U & 0x3fff) + 0xf0000) =
             *(short *)((uint3)(uVar5 & 0x3fff) + 0xf0000) / 6;
      }
      *(char *)((uint3)(sVar2 + 0xacU & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(sVar2 + 0xacU & 0x3fff) + 0xf0000) + '\x01';
      puVar1 = (ushort *)(sVar2 + 0x9a);
      *(undefined2 *)((uint3)((ushort)puVar1 & 0x3fff) + 0xf0000) = 0;
      bVar7 = 0;
      do {
        uVar5 = lib_abs_s16_rt(*(undefined2 *)
                                ((uint3)(sVar2 + 0x9e + (ushort)bVar7 * 2 & 0x3fff) + 0xf0000));
        if (uVar5 != *puVar1 && *puVar1 <= uVar5) {
          *(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0xf0000) = uVar5;
        }
        bVar7 = bVar7 + 1;
      } while (bVar7 < 6);
    }
    else {
      uVar5 = v_lam_flags_b;
      v_lam_flags_b = uVar5 | 0x4000;
    }
    uVar5 = v_eng_state_flags;
    if ((uVar5 & 0x2000) == 0) {
      uVar5 = sVar2 + 0x84;
      uVar4 = DAT_0f218c;
      if (*(ushort *)(sVar2 + 0x8c) <= *(ushort *)((uint3)(uVar5 & 0x3fff) + 0xf0000)) {
        uVar4 = DAT_0f218e;
      }
      uVar4 = lib_lerp_u16(*(undefined2 *)((uint3)(sVar2 + 0x92U & 0x3fff) + 0xf0000),
                           *(short *)((uint3)(uVar5 & 0x3fff) + 0xf0000) << 6,uVar4);
      *(undefined2 *)((uint3)(sVar2 + 0x92U & 0x3fff) + 0xf0000) = uVar4;
      uVar5 = *(ushort *)((uint3)(uVar5 & 0x3fff) + 0xf0000);
      if (uVar5 == *(ushort *)(sVar2 + 0x8e) || uVar5 < *(ushort *)(sVar2 + 0x8e)) {
        uVar4 = DAT_0f218e;
        if (*(short *)((uint3)(sVar2 + 0x96U & 0x3fff) + 0xf0000) < *(short *)(sVar2 + 0x98)) {
          *(undefined2 *)((uint3)((ushort)(sVar2 + 0x98) & 0x3fff) + 0xf0000) =
               *(undefined2 *)((uint3)(sVar2 + 0x96U & 0x3fff) + 0xf0000);
          uVar4 = DAT_0f218e;
        }
      }
      else {
        *(undefined2 *)((uint3)(sVar2 + 0x98U & 0x3fff) + 0xf0000) = 0;
        uVar4 = DAT_0f218c;
      }
      uVar5 = sVar2 + 0x90;
      uVar4 = lib_lerp_u16(*(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0xf0000),
                           *(short *)((uint3)(sVar2 + 0x84U & 0x3fff) + 0xf0000) << 6,uVar4);
      *(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0xf0000) = uVar4;
      uVar4 = lib_absdiff_u16(*(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0xf0000),
                              *(undefined2 *)((uint3)(sVar2 + 0x92U & 0x3fff) + 0xf0000));
      uVar4 = lib_mul_u16_u8_shr8(uVar4,DAT_0f1a11);
      *(undefined2 *)((uint3)(sVar2 + 0x94U & 0x3fff) + 0xf0000) = uVar4;
      uVar4 = lib_clamp_u16(*(undefined2 *)((uint3)(sVar2 + 0x94U & 0x3fff) + 0xf0000),DAT_0f21ca,
                            0x3333);
      *(undefined2 *)((uint3)(sVar2 + 0x94U & 0x3fff) + 0xf0000) = uVar4;
      uVar6 = lib_sub_sat_u16(*(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0xf0000),
                              *(undefined2 *)((uint3)(sVar2 + 0x92U & 0x3fff) + 0xf0000));
      if ((ushort)(*(short *)((uint3)(sVar2 + 0x94U & 0x3fff) + 0xf0000) * 2) < uVar6) {
        uVar6 = v_lam_sw_flags;
        v_lam_sw_flags = uVar6 & 0xefff;
        uVar5 = lib_sub_sat_u16(*(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0xf0000),
                                *(undefined2 *)((uint3)(sVar2 + 0x94U & 0x3fff) + 0xf0000));
        *(ushort *)((uint3)(sVar2 + 0x8eU & 0x3fff) + 0xf0000) = uVar5 >> 6;
        uVar5 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar2 + 0x92U & 0x3fff) + 0xf0000),
                                *(undefined2 *)((uint3)(sVar2 + 0x94U & 0x3fff) + 0xf0000));
        *(ushort *)((uint3)(sVar2 + 0x8cU & 0x3fff) + 0xf0000) = uVar5 >> 6;
      }
      else {
        uVar6 = v_lam_sw_flags;
        v_lam_sw_flags = uVar6 | 0x1000;
        uVar6 = lib_add_sat_u16(*(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0xf0000),
                                *(undefined2 *)((uint3)(sVar2 + 0x92U & 0x3fff) + 0xf0000));
        *(ushort *)((uint3)(sVar2 + 0x8cU & 0x3fff) + 0xf0000) = uVar6 >> 7;
        *(ushort *)((uint3)(sVar2 + 0x8eU & 0x3fff) + 0xf0000) = uVar6 >> 7;
        uVar4 = lib_add_sat_u16(*(short *)((uint3)(sVar2 + 0x8eU & 0x3fff) + 0xf0000) << 6,
                                *(undefined2 *)((uint3)(sVar2 + 0x94U & 0x3fff) + 0xf0000));
        *(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0xf0000) = uVar4;
        uVar4 = lib_sub_sat_u16(*(short *)((uint3)(sVar2 + 0x8cU & 0x3fff) + 0xf0000) << 6,
                                *(undefined2 *)((uint3)(sVar2 + 0x94U & 0x3fff) + 0xf0000));
        *(undefined2 *)((uint3)(sVar2 + 0x92U & 0x3fff) + 0xf0000) = uVar4;
      }
    }
    else {
      *(undefined2 *)((uint3)(sVar2 + 0x98U & 0x3fff) + 0xf0000) = 0;
    }
    uVar5 = v_lam_cl_flags;
    if ((((uVar5 & 1) == 0) ||
        (*(ushort *)((uint3)(sVar2 + 0x90U & 0x3fff) + 0xf0000) <=
         *(ushort *)((uint3)(sVar2 + 0x92U & 0x3fff) + 0xf0000))) ||
       (*(ushort *)((uint3)(sVar2 + 0x8aU & 0x3fff) + 0xf0000) < DAT_0f1924)) {
      uVar5 = v_lam_sw_flags;
      v_lam_sw_flags = uVar5 & 0xdfff;
    }
    else {
      uVar5 = v_lam_sw_flags;
      v_lam_sw_flags = uVar5 | 0x2000;
    }
  }
  else {
    *(undefined2 *)((uint3)(sVar2 + 0x98U & 0x3fff) + 0xf0000) = 0;
  }
  return;
}


/* ---- disassembly ----
0c75fe  mov [-r0],r9
0c7600  mov [-r0],r8
0c7602  mov [-r0],r7
0c7604  mov [-r0],r6
0c7606  mov r8,0xd008
0c760a  jb 0xfda4.0x4,0x0c761a
0c760e  mov r4,0xd4f4
0c7612  and r4,#0x3ff
0c7616  mov [r8+#0x84],r4
0c761a  LAB_0c761a: jnb 0xfd30.0x8,0x0c7622
0c761e  jmpa cc_UC,0x0c7890
0c7622  LAB_0c7622: jb 0xfd30.0xf,0x0c762a
0c7626  jmpa cc_UC,0x0c7890
0c762a  LAB_0c762a: jnb 0xfd4a.0x8,0x0c7632
0c762e  jmpa cc_UC,0x0c7736
0c7632  LAB_0c7632: jnb 0xfd4c.0xe,0x0c7670
0c7636  movb RL6,#0x0
0c7638  LAB_0c7638: mov r4,#0x0
0c763a  mov r5,r8
0c763c  add r5,#0x9e
0c7640  movbz r2,RL6
0c7642  shl r2,#0x1
0c7644  add r5,r2
0c7646  mov [r5],r4
0c7648  addb RL6,#0x1
0c764a  cmpb RL6,#0x5
0c764c  jmpr cc_ULE,0x0c7638
0c764e  mov r4,#0x8000
0c7652  mov 0xd044,r4
0c7656  mov r5,[r8+#0x84]
0c765a  mov [r8+#0x9c],r5
0c765e  bclr 0xfd4c.0xe
0c7660  bset 0xfdb2.0xf
0c7662  movb RL4,#0x0
0c7664  movb [r8+#0xac],RL4
0c7668  mov r4,#0x0
0c766a  mov [r8+#0xaa],r4
0c766e  jmpr cc_UC,0x0c7690
0c7670  LAB_0c7670: mov r7,r8
0c7672  add r7,#0x84
0c7676  mov r12,[r7]
0c7678  mov r4,r8
0c767a  add r4,#0x9c
0c767e  mov r13,[r4]
0c7680  calls 0x098ffa
0c7684  shl r4,#0x6
0c7686  mov 0xd044,r4
0c768a  mov r5,[r7]
0c768c  mov [r8+#0x9c],r5
0c7690  LAB_0c7690: mov r7,r8
0c7692  add r7,#0xac
0c7696  movb RL4,[r7]
0c7698  cmpb RL4,#0x5
0c769a  jmpr cc_ULE,0x0c76a2
0c769c  bset 0xfdb2.0xf
0c769e  movb RL4,#0x0
0c76a0  movb [r7],RL4
0c76a2  LAB_0c76a2: jnb 0xfdb2.0xf,0x0c76c0
0c76a6  movb RL4,[r7]
0c76a8  movbz r4,RL4
0c76aa  shl r4,#0x1
0c76ac  mov r2,r8
0c76ae  add r2,#0x9e
0c76b2  add r2,r4
0c76b4  mov r4,r8
0c76b6  add r4,#0xaa
0c76ba  mov r5,[r4]
0c76bc  sub r5,[r2]
0c76be  mov [r4],r5
0c76c0  LAB_0c76c0: movb RL4,[r7]
0c76c2  movbz r4,RL4
0c76c4  shl r4,#0x1
0c76c6  mov r5,r8
0c76c8  add r5,#0x9e
0c76cc  add r5,r4
0c76ce  mov [r5],0xd044
0c76d2  mov r7,r8
0c76d4  add r7,#0xaa
0c76d8  mov r12,[r7]
0c76da  mov r13,0xd044
0c76de  calls 0x0984b2
0c76e2  mov [r7],r4
0c76e4  jnb 0xfdb2.0xf,0x0c76fa
0c76e8  mov r4,[r7]
0c76ea  mov r5,#0x6
0c76ec  mov 0xfe0e,r4
0c76f0  div r5
0c76f2  mov r4,0xfe0e
0c76f6  mov [r8+#0x96],r4
0c76fa  LAB_0c76fa: mov r4,r8
0c76fc  add r4,#0xac
0c7700  movb RL5,[r4]
0c7702  addb RL5,#0x1
0c7704  movb [r4],RL5
0c7706  mov r4,#0x0
0c7708  mov r7,r8
0c770a  add r7,#0x9a
0c770e  mov [r7],r4
0c7710  movb RL6,#0x0
0c7712  LAB_0c7712: mov r4,r8
0c7714  add r4,#0x9e
0c7718  movbz r5,RL6
0c771a  shl r5,#0x1
0c771c  add r4,r5
0c771e  mov r12,[r4]
0c7720  calls 0x0df434
0c7724  mov r9,r4
0c7726  mov r2,r7
0c7728  cmp r9,[r2]
0c772a  jmpr cc_ULE,0x0c772e
0c772c  mov [r7],r9
0c772e  LAB_0c772e: addb RL6,#0x1
0c7730  cmpb RL6,#0x5
0c7732  jmpr cc_ULE,0x0c7712
0c7734  jmpr cc_UC,0x0c7738
0c7736  LAB_0c7736: bset 0xfd4c.0xe
0c7738  LAB_0c7738: jnb 0xfd30.0xd,0x0c7740
0c773c  jmpa cc_UC,0x0c7868
0c7740  LAB_0c7740: mov r7,r8
0c7742  add r7,#0x84
0c7746  mov r4,[r7]
0c7748  mov r2,r8
0c774a  add r2,#0x8c
0c774e  cmp r4,[r2]
0c7750  jmpr cc_NC,0x0c7758
0c7752  mov r9,0x218c
0c7756  jmpr cc_UC,0x0c775c
0c7758  LAB_0c7758: mov r9,0x218e
0c775c  LAB_0c775c: mov r4,r8
0c775e  add r4,#0x92
0c7762  mov r12,[r4]
0c7764  mov r13,[r7]
0c7766  shl r13,#0x6
0c7768  mov r14,r9
0c776a  calls 0x098580
0c776e  mov r5,r8
0c7770  add r5,#0x92
0c7774  mov [r5],r4
0c7776  mov r4,[r7]
0c7778  mov r2,r8
0c777a  add r2,#0x8e
0c777e  cmp r4,[r2]
0c7780  jmpr cc_ULE,0x0c778e
0c7782  mov r4,#0x0
0c7784  mov [r8+#0x98],r4
0c7788  mov r9,0x218c
0c778c  jmpr cc_UC,0x0c77a6
0c778e  LAB_0c778e: mov r1,r8
0c7790  add r1,#0x96
0c7794  mov r4,[r1]
0c7796  mov r2,r8
0c7798  add r2,#0x98
0c779c  cmp r4,[r2]
0c779e  jmpr cc_SGE,0x0c77a2
0c77a0  mov [r2],[r1]
0c77a2  LAB_0c77a2: mov r9,0x218e
0c77a6  LAB_0c77a6: mov r7,r8
0c77a8  add r7,#0x90
0c77ac  mov r12,[r7]
0c77ae  mov r13,[r8+#0x84]
0c77b2  shl r13,#0x6
0c77b4  mov r14,r9
0c77b6  calls 0x098580
0c77ba  mov [r7],r4
0c77bc  mov r12,[r7]
0c77be  mov r13,[r8+#0x92]
0c77c2  calls 0x099070
0c77c6  mov r12,r4
0c77c8  movbz r13,0x1a11
0c77cc  calls 0x098bee
0c77d0  mov r5,r8
0c77d2  add r5,#0x94
0c77d6  mov [r5],r4
0c77d8  mov r12,[r8+#0x94]
0c77dc  mov r13,0x21ca
0c77e0  mov r14,#0x3333
0c77e4  calls 0x098a20
0c77e8  mov [r8+#0x94],r4
0c77ec  mov r12,[r7]
0c77ee  mov r13,[r8+#0x92]
0c77f2  calls 0x09909e
0c77f6  mov r9,r4
0c77f8  mov r4,[r8+#0x94]
0c77fc  shl r4,#0x1
0c77fe  cmp r9,r4
0c7800  jmpr cc_UGT,0x0c7842
0c7802  bset 0xfdb2.0xc
0c7804  mov r12,[r7]
0c7806  mov r13,[r8+#0x92]
0c780a  calls 0x09854e
0c780e  mov r9,r4
0c7810  mov r4,r9
0c7812  shr r4,#0x1
0c7814  shr r4,#0x6
0c7816  mov [r8+#0x8c],r4
0c781a  mov [r8+#0x8e],r4
0c781e  mov r12,[r8+#0x8e]
0c7822  shl r12,#0x6
0c7824  mov r13,[r8+#0x94]
0c7828  calls 0x09854e
0c782c  mov [r7],r4
0c782e  mov r12,[r8+#0x8c]
0c7832  shl r12,#0x6
0c7834  mov r13,[r8+#0x94]
0c7838  calls 0x09909e
0c783c  mov [r8+#0x92],r4
0c7840  jmpr cc_UC,0x0c786e
0c7842  LAB_0c7842: bclr 0xfdb2.0xc
0c7844  mov r12,[r7]
0c7846  mov r13,[r8+#0x94]
0c784a  calls 0x09909e
0c784e  shr r4,#0x6
0c7850  mov [r8+#0x8e],r4
0c7854  mov r12,[r8+#0x92]
0c7858  mov r13,[r8+#0x94]
0c785c  calls 0x09854e
0c7860  shr r4,#0x6
0c7862  mov [r8+#0x8c],r4
0c7866  jmpr cc_UC,0x0c786e
0c7868  LAB_0c7868: mov r4,#0x0
0c786a  mov [r8+#0x98],r4
0c786e  LAB_0c786e: jnb 0xfdae.0x0,0x0c788c
0c7872  mov r4,[r8+#0x92]
0c7876  mov r5,[r8+#0x90]
0c787a  cmp r4,r5
0c787c  jmpr cc_NC,0x0c788c
0c787e  mov r4,[r8+#0x8a]
0c7882  cmp r4,0x1924
0c7886  jmpr cc_C,0x0c788c
0c7888  bset 0xfdb2.0xd
0c788a  jmpr cc_UC,0x0c7896
0c788c  LAB_0c788c: bclr 0xfdb2.0xd
0c788e  jmpr cc_UC,0x0c7896
0c7890  LAB_0c7890: mov r4,#0x0
0c7892  mov [r8+#0x98],r4
0c7896  LAB_0c7896: mov r6,[r0+]
0c7898  mov r7,[r0+]
0c789a  mov r8,[r0+]
0c789c  mov r9,[r0+]
0c789e  rets
*/
