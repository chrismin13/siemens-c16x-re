// cam_isr_cc14 @ 09ca8e  (158 bytes)

/* ISR CC14 (P2.14 exhaust cam, both edges): edge time F746 = CC14-CC15 (+T1 ext F74A/F74C), tooth
   no. 0xCD42, level FD8E.6, FD8E.5, raises event 5 (exhaust cam phase tasks 0x7D/0x7F) */

void cam_isr_cc14(void)

{
  ushort uVar1;
  short sVar2;
  
  if ((v_crk_flags & 0x2000) == 0) {
    DAT_00f74c = v_t1_ovf;
    if (CC14 < 0) {
      if ((-1 - T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
        DAT_00f74c = v_t1_ovf + -1;
      }
    }
    else {
      __atomic(2);
      if ((T1IC & 0x80) != 0) {
        DAT_00f74c = v_t1_ovf + 1;
      }
    }
    v_camex_edge_stamp = CC14;
    uVar1 = *(short *)((uint3)DAT_00fcfe + 0xfffe) - *(short *)((uint3)DAT_00fcfe + 0xfffc);
    if (0x15 < uVar1) {
      v_tooth_period = uVar1;
    }
    v_camex_edge_ofs = (undefined1 *)(CC14 - CC15);
    if ((v_camex_edge_ofs == (undefined1 *)0x0) || (sVar2 = T0, (short)v_camex_edge_ofs < 0)) {
      v_camex_edge_ofs = v_camex_edge_ofs + v_tooth_period;
      if ((short)v_camex_edge_ofs < 0) {
        v_camex_edge_ofs = (undefined1 *)0x0;
      }
      sVar2 = T0 + -1;
      if (sVar2 == 0) {
        sVar2 = 0x78;
      }
    }
    if (sVar2 < 1) {
      sVar2 = sVar2 + 0x78;
    }
    v_camex_edge_tooth = (undefined1)sVar2;
    v_sched_evt_overrun =
         v_sched_evt_overrun & 0xffdf | v_sched_evt_overrun & 0x20 | v_sched_evt_pend & 0x20;
    v_sched_evt_pend = v_sched_evt_pend & 0xffdf | v_sched_evt_enable & 0x20;
    DAT_00f748 = v_tooth_period;
  }
  v_crk_flags2 = v_crk_flags2 & 0xffbf | ((P2 & 0x4000) >> 0xe) << 6 | 0x20;
  return;
}


/* ---- disassembly ----
09ca8e  scxt 0xfe10,#0xf2bc
09ca92  bmov 0xfd8e.0x6,0xffc0.0xe
09ca96  jb 0xfd8c.0xd,0x09cb26
09ca9a  mov r0,0xfe9c
09ca9e  jmpr cc_N,0x09caae
09caa0  atomic #0x2
09caa2  mov r1,0xf956
09caa6  jnb 0xff9e.0x7,0x09cac6
09caaa  add r1,#0x1
09caac  jmpr cc_UC,0x09cac6
09caae  LAB_09caae: mov r1,0xf956
09cab2  cmp 0xff1e,0xfe52
09cab6  jmpr cc_NN,0x09cac6
09cab8  atomic #0x2
09caba  jnb 0xff9e.0x7,0x09cac0
09cabe  jmpr cc_UC,0x09cac6
09cac0  LAB_09cac0: mov r1,0xf956
09cac4  sub r1,#0x1
09cac6  LAB_09cac6: mov 0xf74a,r0
09caca  mov 0xf74c,r1
09cace  mov r2,0xfe50
09cad2  mov r1,0xfcfe
09cad6  mov r3,[r1+#0xfffc]
09cada  mov r1,[r1+#0xfffe]
09cade  sub r1,r3
09cae0  cmp r1,#0x16
09cae4  jmpr cc_NC,0x09caec
09cae6  mov r1,0xf77c
09caea  jmpr cc_UC,0x09caf0
09caec  LAB_09caec: mov 0xf77c,r1
09caf0  LAB_09caf0: sub r0,0xfe9e
09caf4  jmpr cc_EQ,0x09caf8
09caf6  jmpr cc_NN,0x09cb0a
09caf8  LAB_09caf8: add r0,r1
09cafa  jmpr cc_NN,0x09cafe
09cafc  mov r0,#0x0
09cafe  LAB_09cafe: mov r2,0xfe50
09cb02  sub r2,#0x1
09cb04  jmpr cc_NE,0x09cb0a
09cb06  mov r2,#0x78
09cb0a  LAB_09cb0a: cmp r2,#0x0
09cb0c  jmpr cc_SGT,0x09cb12
09cb0e  add r2,#0x78
09cb12  LAB_09cb12: movb 0xcd42,RL2
09cb16  mov 0xf746,r0
09cb1a  mov 0xf748,r1
09cb1e  bor 0xfdf8.0x5,0xfdf4.0x5
09cb22  bmov 0xfdf4.0x5,0xfdf6.0x5
09cb26  LAB_09cb26: bset 0xfd8e.0x5
09cb28  pop 0xfe10
09cb2a  reti
*/
