// lam_adapt_steady_detect @ 0d76f2  (392 bytes)

/* task 0x25 (every 10th pass = 100 ms): steady-state detector for rear-O2 trim adaptation: PT1 of
   +0x08 (0x705EA, band 0x705EE), rpm 0xE730 (0x7066A, band 0x7067C) and load 0xE732 (0x705FC, band
   0x7060A) -> 0xFD7E.4, air-mass hold +0x5A > 0x70616 -> 0xFDBA.5; 0xFDBA.8 branch disabled
   (0x707DA=65535 > 0x707D8=0) */

void lam_adapt_steady_detect(void)

{
  ushort *puVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  undefined2 unaff_r8;
  byte bVar6;
  
  sVar2 = v_lam_obj_ptr;
  if ((v_obd_dc_flags & 1) == 0) {
    DAT_00e730 = v_rpm;
    DAT_00e732 = v_air_charge_pred;
    DAT_00f4b8 = v_lam_stft_avg;
  }
  else {
    uVar3 = lib_lerp_s16(*(undefined2 *)((uint3)(v_lam_obj_ptr + 0x58U & 0x3fff) + 0x70000),
                         *(undefined2 *)((uint3)(v_lam_obj_ptr + 8U & 0x3fff) + 0x70000),
                         c_lam_steady_stft_k);
    *(undefined2 *)((uint3)(sVar2 + 0x58U & 0x3fff) + 0x70000) = uVar3;
    uVar4 = lib_sub_sat_s16(*(undefined2 *)((uint3)(sVar2 + 8U & 0x3fff) + 0x70000),
                            *(undefined2 *)((uint3)(sVar2 + 0x58U & 0x3fff) + 0x70000));
    if ((short)uVar4 < 0) {
      uVar4 = -uVar4;
    }
    if (uVar4 < c_lam_steady_stft_band) {
      bVar6 = (byte)((ushort)unaff_r8 >> 8) | 0x80;
    }
    else {
      *(undefined2 *)((uint3)(sVar2 + 0x58U & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)(sVar2 + 8U & 0x3fff) + 0x70000);
      bVar6 = 0;
    }
    if ((v_eng_flags3 & 0x20) == 0) {
      DAT_00e730 = lib_lerp_u16(DAT_00e730,v_rpm,c_lam_steady_rpm_k);
      DAT_00e732 = lib_lerp_u16(DAT_00e732,v_air_charge_pred,c_lam_steady_load_k);
      uVar4 = lib_absdiff_u16(v_air_charge_pred,DAT_00e732);
      if (uVar4 < c_lam_steady_load_band) {
        v_eng_flags3 = v_eng_flags3 | 0x10;
      }
      else {
        DAT_00e732 = v_air_charge_pred;
        v_eng_flags3 = v_eng_flags3 & 0xffef;
      }
      uVar4 = lib_absdiff_u16(v_rpm,DAT_00e730);
      if (c_lam_steady_rpm_band <= uVar4) {
        DAT_00e730 = v_rpm;
        v_eng_flags3 = v_eng_flags3 & 0xffef;
      }
    }
    if ((bool)(bVar6 >> 7 & (byte)((v_eng_flags3 & 0x10) >> 4))) {
      puVar1 = (ushort *)(sVar2 + 0x5a);
      if (*(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) <= c_lam_steady_hold_air) {
        uVar3 = lib_mul_u16_shr16(v_air_flow_ref,0x7ff);
        uVar3 = lib_add_sat_u16(*(undefined2 *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000),uVar3);
        *(undefined2 *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) = uVar3;
        if (*puVar1 <= c_lam_steady_hold_air) {
          bVar6 = 0;
        }
      }
    }
    else {
      *(undefined2 *)((uint3)(sVar2 + 0x5aU & 0x3fff) + 0x70000) = 0;
    }
    if ((c_lam_steady_thr_move_set < c_lam_steady_thr_move_clr) ||
       (!(bool)(bVar6 >> 7 & (byte)((v_eng_flags3 & 0x10) >> 4)))) {
      *(undefined2 *)((uint3)(sVar2 + 0x5eU & 0x3fff) + 0x70000) = 0;
      v_cat_purge_flags = v_cat_purge_flags & 0xfeff;
      *(undefined1 *)((uint3)(sVar2 + 0x5cU & 0x3fff) + 0x70000) = 0;
    }
    else {
      uVar5 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar2 + 0x5eU & 0x3fff) + 0x70000),
                              v_thr_angle_delta);
      uVar4 = sVar2 + 0x5c;
      *(char *)((uint3)(uVar4 & 0x3fff) + 0x70000) =
           *(char *)((uint3)(uVar4 & 0x3fff) + 0x70000) + '\x01';
      if (c_lam_steady_decay_per <= *(byte *)((uint3)(uVar4 & 0x3fff) + 0x70000)) {
        *(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = 0;
        uVar5 = lib_sub_sat_u16(uVar5,c_lam_steady_decay_div);
      }
      if (uVar5 < c_lam_steady_thr_move_clr) {
        v_cat_purge_flags = v_cat_purge_flags & 0xfeff;
      }
      else if ((c_lam_steady_thr_move_set < uVar5) || ((v_cat_purge_flags & 0x100) != 0)) {
        v_cat_purge_flags = v_cat_purge_flags | 0x100;
      }
      *(ushort *)((uint3)(sVar2 + 0x5eU & 0x3fff) + 0x70000) = uVar5;
    }
    v_cat_purge_flags = v_cat_purge_flags & 0xffdf | ((PSW & 2) >> 1) << 5;
  }
  return;
}


/* ---- disassembly ----
0d76f2  mov [-r0],r9
0d76f4  mov [-r0],r8
0d76f6  mov [-r0],r6
0d76f8  mov r6,0xf5ec
0d76fc  jb 0xfd60.0x0,0x0d7704
0d7700  jmpa cc_UC,0x0d785a
0d7704  LAB_0d7704: mov r12,[r6+#0x58]
0d7708  mov r13,[r6+#0x8]
0d770c  mov r14,0x5ea
0d7710  calls 0x0a4352
0d7714  mov [r6+#0x58],r4
0d7718  mov r12,[r6+#0x8]
0d771c  mov r13,[r6+#0x58]
0d7720  calls 0x0a4e2a
0d7724  mov r9,r4
0d7726  cmp r9,#0x0
0d7728  jmpr cc_SGE,0x0d772c
0d772a  neg r9
0d772c  LAB_0d772c: cmp r9,0x5ee
0d7730  jmpr cc_NC,0x0d7736
0d7732  bset r8.0xf
0d7734  jmpr cc_UC,0x0d7740
0d7736  LAB_0d7736: mov r8,[r6+#0x8]
0d773a  mov [r6+#0x58],r8
0d773e  bclr r8.0xf
0d7740  LAB_0d7740: jb 0xfd7e.0x5,0x0d77a6
0d7744  mov r12,0xe730
0d7748  mov r13,0xe15a
0d774c  mov r14,0x66a
0d7750  calls 0x0a438a
0d7754  mov 0xe730,r4
0d7758  mov r12,0xe732
0d775c  mov r13,0xd6de
0d7760  mov r14,0x5fc
0d7764  calls 0x0a438a
0d7768  mov 0xe732,r4
0d776c  mov r12,0xd6de
0d7770  mov r13,r4
0d7772  calls 0x0a4ea8
0d7776  cmp r4,0x60a
0d777a  jmpr cc_NC,0x0d7780
0d777c  bset 0xfd7e.0x4
0d777e  jmpr cc_UC,0x0d778a
0d7780  LAB_0d7780: mov r9,0xd6de
0d7784  mov 0xe732,r9
0d7788  bclr 0xfd7e.0x4
0d778a  LAB_0d778a: mov r12,0xe15a
0d778e  mov r13,0xe730
0d7792  calls 0x0a4ea8
0d7796  cmp r4,0x67c
0d779a  jmpr cc_C,0x0d77a6
0d779c  mov r9,0xe15a
0d77a0  mov 0xe730,r9
0d77a4  bclr 0xfd7e.0x4
0d77a6  LAB_0d77a6: bcmp r8.0xf,0xfd7e.0x4
0d77aa  jmpr cc_NC,0x0d77dc
0d77ac  mov r9,r6
0d77ae  add r9,#0x5a
0d77b2  mov r12,[r9]
0d77b4  cmp r12,0x616
0d77b8  jmpr cc_UGT,0x0d77e2
0d77ba  mov r12,0xd6e4
0d77be  mov r13,#0x7ff
0d77c2  calls 0x0a4b74
0d77c6  mov r13,r4
0d77c8  mov r12,[r9]
0d77ca  calls 0x0a42e6
0d77ce  mov [r9],r4
0d77d0  mov r9,[r9]
0d77d2  cmp r9,0x616
0d77d6  jmpr cc_UGT,0x0d77e2
0d77d8  bclr r8.0xf
0d77da  jmpr cc_UC,0x0d77e2
0d77dc  LAB_0d77dc: mov r9,#0x0
0d77de  mov [r6+#0x5a],r9
0d77e2  LAB_0d77e2: mov r9,0x7da
0d77e6  cmp r9,0x7d8
0d77ea  jmpr cc_UGT,0x0d7842
0d77ec  bcmp r8.0xf,0xfd7e.0x4
0d77f0  jmpr cc_NC,0x0d7842
0d77f2  mov r12,[r6+#0x5e]
0d77f6  movbz r13,0xc1f5
0d77fa  calls 0x0a42e6
0d77fe  mov r9,r4
0d7800  mov r12,r6
0d7802  add r12,#0x5c
0d7806  movb RL1,[r12]
0d7808  addb RL1,#0x1
0d780a  movb [r12],RL1
0d780c  movb RL1,[r12]
0d780e  cmpb RL1,0x3d4
0d7812  jmpr cc_C,0x0d7824
0d7814  movb RL1,#0x0
0d7816  movb [r12],RL1
0d7818  mov r12,r9
0d781a  movbz r13,0x3d3
0d781e  calls 0x0a4eb2
0d7822  mov r9,r4
0d7824  LAB_0d7824: cmp r9,0x7da
0d7828  jmpr cc_C,0x0d783a
0d782a  cmp r9,0x7d8
0d782e  jmpr cc_UGT,0x0d7834
0d7830  jnb 0xfdba.0x8,0x0d783c
0d7834  LAB_0d7834: bclr r8.0xf
0d7836  bset 0xfdba.0x8
0d7838  jmpr cc_UC,0x0d783c
0d783a  LAB_0d783a: bclr 0xfdba.0x8
0d783c  LAB_0d783c: mov [r6+#0x5e],r9
0d7840  jmpr cc_UC,0x0d7850
0d7842  LAB_0d7842: mov r9,#0x0
0d7844  mov [r6+#0x5e],r9
0d7848  bclr 0xfdba.0x8
0d784a  movb RL1,#0x0
0d784c  movb [r6+#0x5c],RL1
0d7850  LAB_0d7850: bcmp r8.0xf,0xfd7e.0x4
0d7854  bmov 0xfdba.0x5,0xff10.0x1
0d7858  jmpr cc_UC,0x0d7872
0d785a  LAB_0d785a: mov r8,0xe15a
0d785e  mov 0xe730,r8
0d7862  mov r9,0xd6de
0d7866  mov 0xe732,r9
0d786a  mov r6,0xf468
0d786e  mov 0xf4b8,r6
0d7872  LAB_0d7872: mov r6,[r0+]
0d7874  mov r8,[r0+]
0d7876  mov r9,[r0+]
0d7878  rets
*/
