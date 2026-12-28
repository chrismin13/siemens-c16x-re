// cam_isr_cc13 @ 09c612  (1148 bytes)

/* CORRECTS the older row. Intake cam sensor interrupt, both edges. After sync: stores the edge time
   against the last crank tooth (0xF738) and the tooth number 0xCD3F and raises event 6 (cam
   position). Before sync it watches the time between cam edges as a BACKUP for a missing crank
   signal, not as a quicker start: at the 4th believable edge if the crank never gave 7 good teeth
   (0xFD8C.4 clear), or from the 5th on if still not synchronised, it starts the engine on the cam
   alone (0xFD8E.2, 09c962). 4 edges are about 3 crank turns; crank sync comes earlier */

void cam_isr_cc13(void)

{
  bool bVar1;
  byte bVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  uint uVar6;
  uint uVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  short sVar10;
  undefined1 *puVar11;
  short sVar12;
  ushort uVar13;
  undefined2 in_MDH;
  undefined2 in_MDL;
  ushort uVar14;
  undefined1 *puVar15;
  undefined2 in_MDC;
  
  uVar6 = CONCAT22(DAT_00f786,v_cam_seg_time);
  uVar4 = v_crk_flags2;
  if ((v_crk_flags2 & 4) == 0) {
    if ((v_crk_flags & 0x20) == 0) {
      sVar10 = CONCAT11((char)((ushort)&stack0xfffe >> 8),v_cam_edge_cnt);
      if (v_cam_edge_cnt == 0) {
        T5CON = T5CON | 0x40;
        if ((short)CC13 < 0) {
          DAT_00f73e = v_t1_ovf;
          if ((-1 - T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
            DAT_00f73e = v_t1_ovf + -1;
          }
        }
        else {
          __atomic(2);
          DAT_00f73e = v_t1_ovf;
          if ((T1IC & 0x80) != 0) {
            DAT_00f73e = v_t1_ovf + 1;
          }
        }
        v_camin_edge_stamp = CC13;
        v_cam_edge_cnt = 1;
        uVar14 = v_crk_flags & 0xfeff | ((P2 & 0x2000) >> 0xd) << 8;
        uVar4 = v_crk_flags2 | 0x1000;
      }
      else {
        *(undefined2 *)(sVar10 + -2) = in_MDC;
        *(undefined2 *)(sVar10 + -4) = in_MDH;
        *(undefined2 *)(sVar10 + -6) = in_MDL;
        uVar6 = CONCAT22(DAT_00f786,v_cam_seg_time);
        uVar14 = v_crk_flags;
        uVar4 = v_crk_flags2;
        if ((bool)((byte)(v_crk_flags >> 8) & 1 ^ ((byte)(P2 >> 8) & 0x20) >> 5)) {
          uVar4 = (P2 & 0x2000) >> 0xd;
          uVar5 = uVar4 << 8;
          uVar14 = v_crk_flags & 0xfeff | uVar5;
          uVar13 = CONCAT11((undefined1)DAT_00f786,v_cam_seg_time._1_1_);
          sVar12 = v_t1_ovf;
          if ((short)CC13 < 0) {
            if ((-1 - T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
              sVar12 = v_t1_ovf + -1;
            }
          }
          else {
            __atomic(2);
            if ((T1IC & 0x80) != 0) {
              sVar12 = v_t1_ovf + 1;
            }
          }
          bVar1 = CC13 < v_camin_edge_stamp;
          sVar3 = CC13 - v_camin_edge_stamp;
          v_camin_edge_stamp = CC13;
          if (uVar4 == 0) {
            bVar2 = DAT_00cd40 - DAT_00cd41;
            puVar11 = (undefined1 *)(ushort)bVar2;
          }
          else {
            bVar2 = DAT_00cd41 - DAT_00cd40;
            puVar11 = (undefined1 *)(ushort)bVar2;
          }
          if ((char)bVar2 < '\0') {
            puVar11 = (undefined1 *)(ushort)(byte)((char)puVar11 + 0x78);
          }
          uVar6 = CONCAT22((sVar12 - DAT_00f73e) - (ushort)bVar1,sVar3) / ZEXT24(puVar11);
          v_cam_tooth_period = (ushort)uVar6;
          v_cam_teeth_between = 0x78 - (char)puVar11;
          uVar6 = (uVar6 & 0xffff) * 0x1e;
          v_cam_seg_time = (undefined2)uVar6;
          DAT_00f786 = (undefined2)(uVar6 >> 0x10);
          DAT_00f73e = sVar12;
          if ((0x15 < v_cam_tooth_period) && (v_cam_tooth_period < 0x186b)) {
            if (v_cam_edge_cnt == 1) {
              puVar15 = (undefined1 *)&c_cam_in_mon_edge_a;
            }
            else {
              puVar8 = (undefined1 *)(uVar6 / uVar13);
              puVar15 = (undefined1 *)puVar8;
              if (uVar13 == 0 || (undefined1 *)ZEXT34(&DAT_00ffff) < puVar8) {
                puVar15 = (undefined1 *)0xffff;
              }
            }
            if ((puVar15 <= (undefined1 *)&c_thr_adapt_rest_win) &&
               ((undefined1 *)((short)&DAT_07003f + 1U) <= puVar15)) {
              v_cam_edge_cnt = v_cam_edge_cnt + 1;
              if ((4 < v_cam_edge_cnt) ||
                 ((uVar4 = v_crk_flags2 | 0x1000, 3 < v_cam_edge_cnt && ((v_crk_flags & 0x10) == 0))
                 )) {
                if ((v_crk_flags & 0x4000) == 0) {
                  __atomic(1);
                  CC15IC = CC15IC | 0xff;
                  CCM3 = CCM3 & 0xfff;
                  T6CON = T6CON & 0xffbf;
                  T01CON = T01CON & 0xffbf;
                  T78CON = T78CON & 0xffbf;
                  CRIC = CRIC | 0xff;
                  __atomic(1);
                  __atomic(1);
                  T5CON = T5CON & 0xefc | 0x9f;
                  v_crk_flags = uVar14 | 0x50;
                  v_crk_flags2 = v_crk_flags2 & 0xfeff | 0x1004;
                  sys_trapvec_60();
                  uVar6 = CONCAT22(DAT_00f786,v_cam_seg_time);
                  T0 = 0x1000;
                  __atomic(1);
                  T01CON = T01CON & 0xfff7 | 0x4f;
                  __atomic(1);
                  T78CON = T78CON & 0xfff7 | 0x4f;
                  if ((v_crk_flags & 0x100) == 0) {
                    puVar15 = (undefined1 *)(ushort)(byte)(0x79 - DAT_00cd40);
                  }
                  else {
                    puVar15 = (undefined1 *)(ushort)(byte)(0x79 - DAT_00cd41);
                  }
                  if ((undefined1 *)((short)&DAT_07003b + 1U) < puVar15) {
                    puVar15 = puVar15 + -0x3c;
                  }
                  CC24 = puVar15 + 0x1000;
                  S0EIC = S0EIC & 0xff8d | 0xff;
                  CCM6 = CCM6 & 0xfffa | 0xf;
                  T6IC = T6IC & 0xff83 | 0xff;
                  CAPREL = v_cam_tooth_period;
                  T6 = v_cam_tooth_period;
                  v_tooth_period = v_cam_tooth_period;
                  DAT_00fcf0 = 0xfe52;
                  DAT_00fcf2 = 0xfe9e;
                  PECC4 = (ushort)v_cam_teeth_between;
                  T6CON = 0x80c5;
                  uVar14 = v_crk_flags;
                  uVar4 = v_crk_flags2;
                }
                else {
                  S0EIC = S0EIC | 0xff;
                  T6IC = T6IC | 0xff;
                  __atomic(1);
                  CC13IC = CC13IC | 0xff;
                  __atomic(1);
                  CC15IC = CC15IC | 0xff;
                  T5IC = T5IC | 0xff;
                  CRIC = CRIC | 0xff;
                  T6CON = T6CON & 0xffbf;
                  T5CON = T5CON & 0xffbf;
                  T01CON = T01CON & 0xffbf;
                  T78CON = T78CON & 0xffbf;
                  v_crk_flags3 = v_crk_flags3 & 0xfffe;
                  v_seg_time_t1 = 0xffff;
                  DAT_00f732 = 0xffff;
                  v_seg_period_t5 = 0xffff;
                  v_tooth_period_x120 = 0xffff;
                  uVar14 = v_crk_flags & 0xfebf | uVar5 | 8;
                  uVar4 = v_crk_flags2 & 0xffef | 0x1004;
                }
              }
              goto LAB_09ca8a;
            }
          }
          S0EIC = S0EIC | 0xff;
          T6IC = T6IC | 0xff;
          __atomic(1);
          CC13IC = CC13IC | 0xff;
          __atomic(1);
          CC15IC = CC15IC | 0xff;
          T5IC = T5IC | 0xff;
          CRIC = CRIC | 0xff;
          T6CON = T6CON & 0xffbf;
          T5CON = T5CON & 0xffbf;
          T01CON = T01CON & 0xffbf;
          T78CON = T78CON & 0xffbf;
          v_crk_flags3 = v_crk_flags3 & 0xfffe;
          v_seg_time_t1 = 0xffff;
          DAT_00f732 = 0xffff;
          v_seg_period_t5 = 0xffff;
          v_tooth_period_x120 = 0xffff;
          uVar14 = v_crk_flags & 0xfebf | uVar5 | 8;
          uVar4 = v_crk_flags2 & 0xffef;
        }
      }
    }
    else {
      uVar14 = (P2 & 0x2000) >> 0xd;
      if ((v_eng_flags & 0x40) != 0) {
        if (uVar14 == 0) {
          P8 = P8 | 2;
        }
        else {
          P8 = P8 & 0xfffd;
        }
      }
      if ((v_crk_flags & 0x2000) == 0) {
        if ((short)CC13 < 0) {
          DAT_00f73e = v_t1_ovf;
          if ((-1 - T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
            DAT_00f73e = v_t1_ovf + -1;
          }
        }
        else {
          __atomic(2);
          DAT_00f73e = v_t1_ovf;
          if ((T1IC & 0x80) != 0) {
            DAT_00f73e = v_t1_ovf + 1;
          }
        }
        v_camin_edge_stamp = CC13;
        uVar5 = *(short *)((uint3)DAT_00fcfe + 0xfffe) - *(short *)((uint3)DAT_00fcfe + 0xfffc);
        if (0x15 < uVar5) {
          v_tooth_period = uVar5;
        }
        v_camin_edge_ofs = (undefined1 *)(CC13 - CC15);
        if ((v_camin_edge_ofs == (undefined1 *)0x0) || (sVar12 = T0, (short)v_camin_edge_ofs < 0)) {
          v_camin_edge_ofs = v_camin_edge_ofs + v_tooth_period;
          if ((short)v_camin_edge_ofs < 0) {
            v_camin_edge_ofs = (undefined1 *)0x0;
          }
          sVar12 = T0 + -1;
        }
        if (sVar12 < 1) {
          sVar12 = sVar12 + 0x78;
        }
        v_camin_edge_tooth = (undefined1)sVar12;
        v_sched_evt_overrun =
             v_sched_evt_overrun & 0xffbf | v_sched_evt_overrun & 0x40 | v_sched_evt_pend & 0x40;
        v_sched_evt_pend = v_sched_evt_pend & 0xffbf | v_sched_evt_enable & 0x40;
        DAT_00f73a = v_tooth_period;
      }
      uVar14 = v_crk_flags & 0xfeff | uVar14 << 8 | 0x80;
    }
  }
  else {
    uVar14 = v_crk_flags;
    if ((bool)((byte)(v_crk_flags >> 8) & 1 ^ ((byte)(P2 >> 8) & 0x20) >> 5)) {
      uVar14 = (P2 & 0x2000) >> 0xd;
      uVar4 = uVar14 << 8;
      T6CON = T6CON & 0xffbf;
      sVar12 = v_t1_ovf;
      if ((short)CC13 < 0) {
        if ((-1 - T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
          sVar12 = v_t1_ovf + -1;
        }
      }
      else {
        __atomic(2);
        if ((T1IC & 0x80) != 0) {
          sVar12 = v_t1_ovf + 1;
        }
      }
      bVar1 = CC13 < v_camin_edge_stamp;
      sVar3 = CC13 - v_camin_edge_stamp;
      v_camin_edge_stamp = CC13;
      if (uVar14 == 0) {
        bVar2 = DAT_00cd40 - DAT_00cd41;
        puVar9 = (undefined1 *)(ushort)bVar2;
      }
      else {
        bVar2 = DAT_00cd41 - DAT_00cd40;
        puVar9 = (undefined1 *)(ushort)bVar2;
      }
      if ((char)bVar2 < '\0') {
        puVar9 = (undefined1 *)(ushort)(byte)((char)puVar9 + 0x78);
      }
      uVar6 = CONCAT22((sVar12 - DAT_00f73e) - (ushort)bVar1,sVar3) / ZEXT24(puVar9);
      v_cam_tooth_period = (ushort)uVar6;
      v_cam_teeth_between = 0x78 - (char)puVar9;
      uVar6 = (uVar6 & 0xffff) * 0x1e;
      DAT_00f73e = sVar12;
      if ((0x15 < v_cam_tooth_period) && (v_cam_tooth_period < 0x186b)) {
        uVar7 = uVar6 / CONCAT11((undefined1)DAT_00f786,v_cam_seg_time._1_1_);
        uVar14 = (ushort)uVar7;
        if (CONCAT11((undefined1)DAT_00f786,v_cam_seg_time._1_1_) == 0 || 0xffff < uVar7) {
          uVar14 = 0xffff;
        }
        if ((uVar14 < 0x801) && (0x1f < uVar14)) {
          if ((PECC4 & 0xff) == 0) {
            PECC4 = (ushort)v_cam_teeth_between;
            CAPREL = v_cam_tooth_period;
          }
          else {
            CAPREL = 0x16;
            v_crk_flags2 = v_crk_flags2 | 0x8000;
            v_cam_tooth_period =
                 v_cam_tooth_period -
                 (short)(((uint)(PECC4 & 0xff) * 0x16) / (uint)v_cam_teeth_between);
          }
          v_tooth_period = v_cam_tooth_period;
          T6 = CAPREL;
          T6CON = T6CON | 0x40;
          uVar14 = v_crk_flags & 0xfeff | uVar4;
          uVar4 = v_crk_flags2;
          goto LAB_09ca8a;
        }
      }
      S0EIC = S0EIC | 0xff;
      T6IC = T6IC | 0xff;
      __atomic(1);
      CC13IC = CC13IC | 0xff;
      __atomic(1);
      CC15IC = CC15IC | 0xff;
      T5IC = T5IC | 0xff;
      CRIC = CRIC | 0xff;
      T5CON = T5CON & 0xffbf;
      T01CON = T01CON & 0xffbf;
      T78CON = T78CON & 0xffbf;
      v_crk_flags3 = v_crk_flags3 & 0xfffe;
      v_seg_time_t1 = 0xffff;
      DAT_00f732 = 0xffff;
      v_seg_period_t5 = 0xffff;
      v_tooth_period_x120 = 0xffff;
      uVar14 = v_crk_flags & 0xfebf | uVar4 | 8;
      uVar4 = v_crk_flags2 & 0xffef;
    }
  }
LAB_09ca8a:
  v_crk_flags2 = uVar4;
  v_crk_flags = uVar14;
  DAT_00f786 = (undefined2)(uVar6 >> 0x10);
  v_cam_seg_time = (undefined2)uVar6;
  return;
}


/* ---- disassembly ----
09c612  scxt 0xfe10,#0xf2bc
09c616  jb 0xfd8e.0x2,0x09c61e
09c61a  jmpa cc_UC,0x09c774
09c61e  LAB_09c61e: scxt 0xff0e,#0x0
09c622  push 0xfe0c
09c624  push 0xfe0e
09c626  bcmp 0xfd8c.0x8,0xffc0.0xd
09c62a  jmpa cc_NN,0x09c76a
09c62e  bmov 0xfd8c.0x8,0xffc0.0xd
09c632  bclr 0xff48.0x6
09c634  movb RL2,0xf785
09c638  movb RH2,0xf786
09c63c  mov r0,0xfe9a
09c640  jmpr cc_N,0x09c650
09c642  atomic #0x2
09c644  mov r1,0xf956
09c648  jnb 0xff9e.0x7,0x09c668
09c64c  add r1,#0x1
09c64e  jmpr cc_UC,0x09c668
09c650  LAB_09c650: mov r1,0xf956
09c654  cmp 0xff1e,0xfe52
09c658  jmpr cc_NN,0x09c668
09c65a  atomic #0x2
09c65c  jnb 0xff9e.0x7,0x09c662
09c660  jmpr cc_UC,0x09c668
09c662  LAB_09c662: mov r1,0xf956
09c666  sub r1,#0x1
09c668  LAB_09c668: mov 0xfe0e,r0
09c66c  sub 0xfe0e,0xf73c
09c670  mov 0xfe0c,r1
09c674  subc 0xfe0c,0xf73e
09c678  mov 0xf73c,r0
09c67c  mov 0xf73e,r1
09c680  jnb 0xfd8c.0x8,0x09c68e
09c684  movbz r0,0xcd41
09c688  subb RL0,0xcd40
09c68c  jmpr cc_UC,0x09c696
09c68e  LAB_09c68e: movbz r0,0xcd40
09c692  subb RL0,0xcd41
09c696  LAB_09c696: jmpr cc_NN,0x09c69c
09c698  addb RL0,#0x78
09c69c  LAB_09c69c: divlu r0
09c69e  mov 0xf77e,0xfe0e
09c6a2  negb RL0
09c6a4  addb RL0,#0x78
09c6a8  movb 0xcd4a,RL0
09c6ac  mov r0,#0x1e
09c6b0  mov r1,0xfe0e
09c6b4  mulu r0,r1
09c6b6  mov 0xf784,0xfe0e
09c6ba  mov 0xf786,0xfe0c
09c6be  mov r0,0xf77e
09c6c2  cmp r0,#0x16
09c6c6  jmpr cc_C,0x09c72a
09c6c8  cmp r0,#0x186a
09c6cc  jmpr cc_UGT,0x09c72a
09c6ce  mov 0xfe0e,0xf784
09c6d2  mov 0xfe0c,0xf786
09c6d6  divlu r2
09c6d8  jmpr cc_NV,0x09c6de
09c6da  mov 0xfe0e,0xff1e
09c6de  LAB_09c6de: mov r0,0xfe0e
09c6e2  cmp r0,#0x800
09c6e6  jmpr cc_UGT,0x09c72a
09c6e8  cmp r0,#0x20
09c6ec  jmpr cc_C,0x09c72a
09c6ee  movbz r0,0xfec8
09c6f2  jmpr cc_NE,0x09c704
09c6f4  mov 0xfe4a,0xf77e
09c6f8  movbz r2,0xcd4a
09c6fc  or r2,#0x0
09c6fe  mov 0xfec8,r2
09c702  jmpr cc_UC,0x09c71a
09c704  LAB_09c704: mov 0xfe4a,#0x16
09c708  bset 0xfd8e.0xf
09c70a  mov r1,#0x16
09c70e  mulu r0,r1
09c710  movbz r0,0xcd4a
09c714  divlu r0
09c716  sub 0xf77e,0xfe0e
09c71a  LAB_09c71a: mov r0,0xf77e
09c71e  mov 0xf77c,r0
09c722  mov 0xfe48,0xfe4a
09c726  bset 0xff48.0x6
09c728  jmpr cc_UC,0x09c76a
09c72a  LAB_09c72a: extr #0x1
09c72c  bfldl 0xff70,#0x0,#0xff
09c730  bfldl 0xff68,#0x0,#0xff
09c734  atomic #0x1
09c736  bfldl 0xff92,#0x0,#0xff
09c73a  atomic #0x1
09c73c  bfldl 0xff96,#0x0,#0xff
09c740  bfldl 0xff66,#0x0,#0xff
09c744  bfldl 0xff6a,#0x0,#0xff
09c748  bclr 0xff48.0x6
09c74a  bclr 0xff46.0x6
09c74c  bclr 0xff50.0x6
09c74e  bclr 0xff20.0x6
09c750  bclr 0xfd8c.0x6
09c752  bset 0xfd8c.0x3
09c754  bclr 0xfd90.0x0
09c756  mov 0xf730,0xff1e
09c75a  mov 0xf732,0xff1e
09c75e  bclr 0xfd8e.0x4
09c760  mov 0xf788,0xff1e
09c764  mov 0xf744,0xff1e
09c768  jmpr cc_UC,0x09c76a
09c76a  LAB_09c76a: pop 0xfe0e
09c76c  pop 0xfe0c
09c76e  pop 0xff0e
09c770  jmpa cc_UC,0x09ca8a
09c774  LAB_09c774: jnb 0xfd8c.0x5,0x09c81a
09c778  bmov 0xfd8c.0x8,0xffc0.0xd
09c77c  jnb 0xfdbe.0x6,0x09c78a
09c780  jb 0xfd8c.0x8,0x09c788
09c784  bset 0xffd4.0x1
09c786  jmpr cc_UC,0x09c78a
09c788  LAB_09c788: bclr 0xffd4.0x1
09c78a  LAB_09c78a: jb 0xfd8c.0xd,0x09c814
09c78e  mov r0,0xfe9a
09c792  jmpr cc_N,0x09c7a2
09c794  atomic #0x2
09c796  mov r1,0xf956
09c79a  jnb 0xff9e.0x7,0x09c7ba
09c79e  add r1,#0x1
09c7a0  jmpr cc_UC,0x09c7ba
09c7a2  LAB_09c7a2: mov r1,0xf956
09c7a6  cmp 0xff1e,0xfe52
09c7aa  jmpr cc_NN,0x09c7ba
09c7ac  atomic #0x2
09c7ae  jnb 0xff9e.0x7,0x09c7b4
09c7b2  jmpr cc_UC,0x09c7ba
09c7b4  LAB_09c7b4: mov r1,0xf956
09c7b8  sub r1,#0x1
09c7ba  LAB_09c7ba: mov 0xf73c,r0
09c7be  mov 0xf73e,r1
09c7c2  mov r2,0xfe50
09c7c6  mov r1,0xfcfe
09c7ca  mov r3,[r1+#0xfffc]
09c7ce  mov r1,[r1+#0xfffe]
09c7d2  sub r1,r3
09c7d4  cmp r1,#0x16
09c7d8  jmpr cc_NC,0x09c7e0
09c7da  mov r1,0xf77c
09c7de  jmpr cc_UC,0x09c7e4
09c7e0  LAB_09c7e0: mov 0xf77c,r1
09c7e4  LAB_09c7e4: sub r0,0xfe9e
09c7e8  jmpr cc_EQ,0x09c7ec
09c7ea  jmpr cc_NN,0x09c7f8
09c7ec  LAB_09c7ec: add r0,r1
09c7ee  jmpr cc_NN,0x09c7f2
09c7f0  mov r0,#0x0
09c7f2  LAB_09c7f2: mov r2,0xfe50
09c7f6  sub r2,#0x1
09c7f8  LAB_09c7f8: cmp r2,#0x0
09c7fa  jmpr cc_SGT,0x09c800
09c7fc  add r2,#0x78
09c800  LAB_09c800: movb 0xcd3f,RL2
09c804  mov 0xf738,r0
09c808  mov 0xf73a,r1
09c80c  bor 0xfdf8.0x6,0xfdf4.0x6
09c810  bmov 0xfdf4.0x6,0xfdf6.0x6
09c814  LAB_09c814: bset 0xfd8c.0x7
09c816  jmpa cc_UC,0x09ca8a
09c81a  LAB_09c81a: movb RL0,0xcd4b
09c81e  jmpr cc_NE,0x09c864
09c820  bmov 0xfd8c.0x8,0xffc0.0xd
09c824  bset 0xfd8e.0xc
09c826  bset 0xff46.0x6
09c828  mov r0,0xfe9a
09c82c  jmpr cc_N,0x09c83c
09c82e  atomic #0x2
09c830  mov r1,0xf956
09c834  jnb 0xff9e.0x7,0x09c854
09c838  add r1,#0x1
09c83a  jmpr cc_UC,0x09c854
09c83c  LAB_09c83c: mov r1,0xf956
09c840  cmp 0xff1e,0xfe52
09c844  jmpr cc_NN,0x09c854
09c846  atomic #0x2
09c848  jnb 0xff9e.0x7,0x09c84e
09c84c  jmpr cc_UC,0x09c854
09c84e  LAB_09c84e: mov r1,0xf956
09c852  sub r1,#0x1
09c854  LAB_09c854: mov 0xf73c,r0
09c858  mov 0xf73e,r1
09c85c  subb 0xcd4b,0xff1e
09c860  jmpa cc_UC,0x09ca8a
09c864  LAB_09c864: scxt 0xff0e,#0x0
09c868  push 0xfe0c
09c86a  push 0xfe0e
09c86c  bcmp 0xfd8c.0x8,0xffc0.0xd
09c870  jmpa cc_NN,0x09ca84
09c874  bmov 0xfd8c.0x8,0xffc0.0xd
09c878  movb RL2,0xf785
09c87c  movb RH2,0xf786
09c880  mov r0,0xfe9a
09c884  jmpr cc_N,0x09c894
09c886  atomic #0x2
09c888  mov r1,0xf956
09c88c  jnb 0xff9e.0x7,0x09c8ac
09c890  add r1,#0x1
09c892  jmpr cc_UC,0x09c8ac
09c894  LAB_09c894: mov r1,0xf956
09c898  cmp 0xff1e,0xfe52
09c89c  jmpr cc_NN,0x09c8ac
09c89e  atomic #0x2
09c8a0  jnb 0xff9e.0x7,0x09c8a6
09c8a4  jmpr cc_UC,0x09c8ac
09c8a6  LAB_09c8a6: mov r1,0xf956
09c8aa  sub r1,#0x1
09c8ac  LAB_09c8ac: mov 0xfe0e,r0
09c8b0  sub 0xfe0e,0xf73c
09c8b4  mov 0xfe0c,r1
09c8b8  subc 0xfe0c,0xf73e
09c8bc  mov 0xf73c,r0
09c8c0  mov 0xf73e,r1
09c8c4  jnb 0xfd8c.0x8,0x09c8d2
09c8c8  movbz r0,0xcd41
09c8cc  subb RL0,0xcd40
09c8d0  jmpr cc_UC,0x09c8da
09c8d2  LAB_09c8d2: movbz r0,0xcd40
09c8d6  subb RL0,0xcd41
09c8da  LAB_09c8da: jmpr cc_NN,0x09c8e0
09c8dc  addb RL0,#0x78
09c8e0  LAB_09c8e0: divlu r0
09c8e2  mov 0xf77e,0xfe0e
09c8e6  negb RL0
09c8e8  addb RL0,#0x78
09c8ec  movb 0xcd4a,RL0
09c8f0  mov r0,#0x1e
09c8f4  mov r1,0xfe0e
09c8f8  mulu r0,r1
09c8fa  mov 0xf784,0xfe0e
09c8fe  mov 0xf786,0xfe0c
09c902  mov r0,0xf77e
09c906  cmp r0,#0x16
09c90a  jmpa cc_C,0x09ca44
09c90e  cmp r0,#0x186a
09c912  jmpa cc_UGT,0x09ca44
09c916  movb RL0,0xcd4b
09c91a  cmpb RL0,#0x1
09c91c  jmpr cc_NE,0x09c924
09c91e  mov r0,#0x100
09c922  jmpr cc_UC,0x09c938
09c924  LAB_09c924: mov 0xfe0e,0xf784
09c928  mov 0xfe0c,0xf786
09c92c  divlu r2
09c92e  jmpr cc_NV,0x09c934
09c930  mov 0xfe0e,0xff1e
09c934  LAB_09c934: mov r0,0xfe0e
09c938  LAB_09c938: cmp r0,#0x400
09c93c  jmpa cc_UGT,0x09ca44
09c940  cmp r0,#0x40
09c944  jmpa cc_C,0x09ca44
09c948  bset 0xfd8e.0xc
09c94a  subb 0xcd4b,0xff1e
09c94e  movb RL0,0xcd4b
09c952  cmpb RL0,#0x4
09c954  jmpr cc_UGT,0x09c962
09c956  jmpa cc_C,0x09ca84
09c95a  jnb 0xfd8c.0x4,0x09c962
09c95e  jmpa cc_UC,0x09ca84
09c962  LAB_09c962: bset 0xfd8e.0x2
09c964  jnb 0xfd8c.0xe,0x09c9a8
09c968  extr #0x1
09c96a  bfldl 0xff70,#0x0,#0xff
09c96e  bfldl 0xff68,#0x0,#0xff
09c972  atomic #0x1
09c974  bfldl 0xff92,#0x0,#0xff
09c978  atomic #0x1
09c97a  bfldl 0xff96,#0x0,#0xff
09c97e  bfldl 0xff66,#0x0,#0xff
09c982  bfldl 0xff6a,#0x0,#0xff
09c986  bclr 0xff48.0x6
09c988  bclr 0xff46.0x6
09c98a  bclr 0xff50.0x6
09c98c  bclr 0xff20.0x6
09c98e  bclr 0xfd8c.0x6
09c990  bset 0xfd8c.0x3
09c992  bclr 0xfd90.0x0
09c994  mov 0xf730,0xff1e
09c998  mov 0xf732,0xff1e
09c99c  bclr 0xfd8e.0x4
09c99e  mov 0xf788,0xff1e
09c9a2  mov 0xf744,0xff1e
09c9a6  jmpr cc_UC,0x09ca84
09c9a8  LAB_09c9a8: atomic #0x1
09c9aa  bfldl 0xff96,#0x0,#0xff
09c9ae  bfldh 0xff58,#0xf0,#0x0
09c9b2  bclr 0xff48.0x6
09c9b4  bclr 0xff50.0x6
09c9b6  bclr 0xff20.0x6
09c9b8  bfldl 0xff6a,#0x0,#0xff
09c9bc  atomic #0x1
09c9be  bfldl 0xff46,#0x3,#0x9f
09c9c2  atomic #0x1
09c9c4  bfldh 0xff46,#0xf1,#0x0
09c9c8  bset 0xfd8c.0x6
09c9ca  bset 0xfd8c.0x4
09c9cc  bclr 0xfd8e.0x8
09c9ce  trap #0x000180
09c9d0  extr #0x1
09c9d2  mov 0xfe50,#0x1000
09c9d6  atomic #0x1
09c9d8  bfldl 0xff50,#0x8,#0x4f
09c9dc  atomic #0x1
09c9de  bfldl 0xff20,#0x8,#0x4f
09c9e2  bset 0xff20.0x6
09c9e4  mov r0,#0x79
09c9e8  jnb 0xfd8c.0x8,0x09c9f2
09c9ec  subb RL0,0xcd41
09c9f0  jmpr cc_UC,0x09c9f6
09c9f2  LAB_09c9f2: subb RL0,0xcd40
09c9f6  LAB_09c9f6: cmp r0,#0x3c
09c9fa  jmpr cc_ULE,0x09ca00
09c9fc  sub r0,#0x3c
09ca00  LAB_09ca00: mov 0xfe70,r0
09ca04  add 0xfe70,#0x1000
09ca08  extr #0x1
09ca0a  bfldl 0xff70,#0x72,#0xff
09ca0e  bfldl 0xff26,#0x5,#0xf
09ca12  bfldl 0xff68,#0x7c,#0xff
09ca16  mov 0xfe4a,0xf77e
09ca1a  mov 0xfe48,0xfe4a
09ca1e  mov 0xf77c,0xfe4a
09ca22  mov r0,#0xfe52
09ca26  mov 0xfcf0,r0
09ca2a  mov r0,#0xfe9e
09ca2e  mov 0xfcf2,r0
09ca32  movbz r0,0xcd4a
09ca36  or r0,#0x0
09ca38  mov 0xfec8,r0
09ca3c  mov 0xff48,#0x8085
09ca40  bset 0xff48.0x6
09ca42  jmpr cc_UC,0x09ca84
09ca44  LAB_09ca44: extr #0x1
09ca46  bfldl 0xff70,#0x0,#0xff
09ca4a  bfldl 0xff68,#0x0,#0xff
09ca4e  atomic #0x1
09ca50  bfldl 0xff92,#0x0,#0xff
09ca54  atomic #0x1
09ca56  bfldl 0xff96,#0x0,#0xff
09ca5a  bfldl 0xff66,#0x0,#0xff
09ca5e  bfldl 0xff6a,#0x0,#0xff
09ca62  bclr 0xff48.0x6
09ca64  bclr 0xff46.0x6
09ca66  bclr 0xff50.0x6
09ca68  bclr 0xff20.0x6
09ca6a  bclr 0xfd8c.0x6
09ca6c  bset 0xfd8c.0x3
09ca6e  bclr 0xfd90.0x0
09ca70  mov 0xf730,0xff1e
09ca74  mov 0xf732,0xff1e
09ca78  bclr 0xfd8e.0x4
09ca7a  mov 0xf788,0xff1e
09ca7e  mov 0xf744,0xff1e
09ca82  jmpr cc_UC,0x09ca84
09ca84  LAB_09ca84: pop 0xfe0e
09ca86  pop 0xfe0c
09ca88  pop 0xff0e
09ca8a  LAB_09ca8a: pop 0xfe10
09ca8c  reti
*/
