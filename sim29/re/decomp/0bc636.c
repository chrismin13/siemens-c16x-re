// cam_pwm_idle_hold @ 0bc636  (754 bytes)

/* 10ms drives park-hold, actuator-override, exhaust unstick, or cold-flush duty to PW2/PW3 when
   stopped or state 0 (S75 twin 0c070e) */

void cam_pwm_idle_hold(void)

{
  short sVar1;
  undefined2 uVar2;
  short sVar3;
  byte bVar4;
  undefined1 uVar5;
  ushort uVar6;
  bool bVar7;
  ushort uVar8;
  short sVar9;
  
  sVar3 = v_cam_struct_ptr;
  sVar9 = v_cam_param_ptr;
  bVar7 = false;
  uVar8 = v_eng_state_flags;
  if (((uVar8 & 0x100) != 0) || (sVar1 = v_cam_ctrl_state, sVar1 == 0)) {
    bVar7 = true;
    if (*(char *)((uint3)(sVar3 + 0xe9U & 0x3fff) + 0xf0000) == '\0') {
      uVar8 = v_cam_flags_a;
      if ((uVar8 & 0x200) == 0) {
        if (sVar9 == -0x3394) {
          *(ushort *)((uint3)(sVar3 + 0xd2U & 0x3fff) + 0xf0000) = (ushort)bRam0f0c80 << 8;
        }
        if (sVar9 == -0x327e) {
          *(ushort *)((uint3)(sVar3 + 0xd2U & 0x3fff) + 0xf0000) = (ushort)bRam0f0d97 << 8;
        }
      }
      else {
        if (sVar9 == -0x3394) {
          bVar4 = v_cam_in_flush_duty;
          *(ushort *)((uint3)(sVar3 + 0xd2U & 0x3fff) + 0xf0000) = (ushort)bVar4 << 8;
        }
        if (sVar9 == -0x327e) {
          bVar4 = v_cam_ex_flush_duty;
          *(ushort *)((uint3)(sVar3 + 0xd2U & 0x3fff) + 0xf0000) = (ushort)bVar4 << 8;
        }
      }
    }
    else {
      *(undefined2 *)((uint3)(sVar3 + 0xd2U & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(sVar3 + 0xeaU & 0x3fff) + 0xf0000);
      bVar7 = true;
    }
  }
  if ((sVar9 == -0x327e) && (*(short *)((uint3)(sVar3 + 0x34U & 0x3fff) + 0xf0000) == 1)) {
    uVar8 = v_cam_flags_b;
    if (((uVar8 & 0x2000) == 0) || (uVar8 = v_cam_flags_a, (uVar8 & 0x100) == 0)) {
      uVar8 = v_cam_flags_b;
      if ((((uVar8 & 0x20) != 0) && (uVar8 = v_cam_flags_b, (uVar8 & 0x2000) == 0)) ||
         ((uVar8 = v_cam_flags_b, (uVar8 & 0x40) != 0 &&
          (uVar8 = v_cam_flags_a, (uVar8 & 0x100) == 0)))) {
        *(undefined2 *)((uint3)(sVar3 + 0xd2U & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(sVar3 + 0xd4U & 0x3fff) + 0xf0000);
        bVar7 = true;
      }
    }
    else {
      bVar7 = true;
      uVar5 = DAT_00e1ae;
      uVar8 = lib_step1d_u8_x8(0x6f86,uVar5);
      *(ushort *)((uint3)(sVar3 + 0xd2U & 0x3fff) + 0xf0000) = (uVar8 & 0xff) * (ushort)bRam0f0d96;
    }
  }
  uVar8 = v_cam_flags_b;
  uVar6 = v_cam_flags_b;
  v_cam_flags_b = uVar6 & 0xffdf | ((uVar8 & 0x2000) >> 0xd) << 5;
  uVar8 = v_cam_flags_a;
  uVar6 = v_cam_flags_b;
  v_cam_flags_b = uVar6 & 0xffbf | ((uVar8 & 0x100) >> 8) << 6;
  if (!bVar7) {
    return;
  }
  if (sVar3 == -0x3482) {
    sVar9 = v_cam_pwm_freq_a;
    sVar1 = DAT_00fb62;
    if (sVar9 == sVar1) {
      sVar9 = DAT_00cc50;
      sVar1 = DAT_00fb64;
      if (sVar9 == sVar1) {
        if (DAT_00f5a8 == '\0') {
          if (DAT_00f5ab == '\0') {
            sVar9 = DAT_00fb60;
            uVar8 = DAT_00cc50;
            DAT_00fb66 = (short)((uint)(sVar9 + 1) * (uint)uVar8 >> 0x10);
          }
          else {
            sVar9 = DAT_00fb60;
            uVar8 = DAT_00cc50;
            DAT_00fb5c = (short)((uint)(sVar9 + 1) * (uint)uVar8 >> 0x10);
          }
        }
        else {
          sVar9 = DAT_00fb60;
          uVar8 = DAT_00cc50;
          v_vvt_in_pwm2_duty = (short)((uint)(sVar9 + 1) * (uint)uVar8 >> 0x10);
        }
        goto LAB_0bc818;
      }
    }
    uVar8 = v_cam_pwm_freq_a;
    if (4 < uVar8) {
      DAT_00fb62 = uVar8;
      uVar2 = DAT_00cc50;
      DAT_00fb64 = uVar2;
      DAT_00f5a8 = 0;
      if (0x16d < uVar8) {
        uVar2 = v_cam_pwm_freq_a;
        sVar9 = lib_rt_div_s32();
        DAT_00fb60 = sVar9 + -1;
      }
      else {
        uVar2 = v_cam_pwm_freq_a;
        sVar9 = lib_rt_div_s32();
        DAT_00fb60 = sVar9 + -1;
      }
      DAT_00f5a9 = 0x16d >= uVar8;
      sVar9 = DAT_00fb60;
      uVar8 = DAT_00cc50;
      v_vvt_in_pwm2_duty = (short)((uint)(sVar9 + 1) * (uint)uVar8 >> 0x10);
      DAT_00f5a8 = '\x01';
    }
  }
LAB_0bc818:
  if (sVar3 == -0x336c) {
    sVar9 = v_cam_pwm_freq_a;
    sVar3 = DAT_00fb78;
    if (sVar9 == sVar3) {
      sVar9 = DAT_00cd66;
      sVar3 = DAT_00fb7a;
      if (sVar9 == sVar3) {
        if (DAT_00f5ad != '\0') {
          sVar9 = DAT_00fb76;
          uVar8 = DAT_00cd66;
          v_vvt_ex_pwm3_duty = (short)((uint)(sVar9 + 1) * (uint)uVar8 >> 0x10);
          return;
        }
        if (DAT_00f5b0 == '\0') {
          sVar9 = DAT_00fb76;
          uVar8 = DAT_00cd66;
          DAT_00fb7c = (short)((uint)(sVar9 + 1) * (uint)uVar8 >> 0x10);
          return;
        }
        sVar9 = DAT_00fb76;
        uVar8 = DAT_00cd66;
        DAT_00fb72 = (short)((uint)(sVar9 + 1) * (uint)uVar8 >> 0x10);
        return;
      }
    }
    uVar8 = v_cam_pwm_freq_a;
    if (4 < uVar8) {
      DAT_00fb78 = uVar8;
      uVar2 = DAT_00cd66;
      DAT_00fb7a = uVar2;
      DAT_00f5ad = 0;
      if (0x16d < uVar8) {
        uVar2 = v_cam_pwm_freq_a;
        sVar9 = lib_rt_div_s32();
        DAT_00fb76 = sVar9 + -1;
      }
      else {
        uVar2 = v_cam_pwm_freq_a;
        sVar9 = lib_rt_div_s32();
        DAT_00fb76 = sVar9 + -1;
      }
      DAT_00f5ae = 0x16d >= uVar8;
      sVar9 = DAT_00fb76;
      uVar8 = DAT_00cd66;
      v_vvt_ex_pwm3_duty = (short)((uint)(sVar9 + 1) * (uint)uVar8 >> 0x10);
      DAT_00f5ad = '\x01';
    }
  }
  return;
}


/* ---- disassembly ----
0bc636  mov [-r0],r9
0bc638  mov [-r0],r8
0bc63a  mov [-r0],r6
0bc63c  mov r8,0xcdac
0bc640  mov r9,0xcdaa
0bc644  movb RL6,#0x0
0bc646  jb 0xfd30.0x8,0x0bc652
0bc64a  mov r4,0xcb58
0bc64e  cmp r4,#0x0
0bc650  jmpr cc_NE,0x0bc6b0
0bc652  LAB_0bc652: movb RL6,#0x1
0bc654  movb RL4,[r8+#0xe9]
0bc658  cmpb RL4,#0x0
0bc65a  jmpr cc_NE,0x0bc6a8
0bc65c  jnb 0xfd40.0x9,0x0bc682
0bc660  cmp r9,#0xcc6c
0bc664  jmpr cc_NE,0x0bc670
0bc666  movbz r4,0xe19e
0bc66a  shl r4,#0x8
0bc66c  mov [r8+#0xd2],r4
0bc670  LAB_0bc670: cmp r9,#0xcd82
0bc674  jmpr cc_NE,0x0bc6b0
0bc676  movbz r4,0xe19f
0bc67a  shl r4,#0x8
0bc67c  mov [r8+#0xd2],r4
0bc680  jmpr cc_UC,0x0bc6b0
0bc682  LAB_0bc682: cmp r9,#0xcc6c
0bc686  jmpr cc_NE,0x0bc694
0bc688  movb RL4,[r9+#0x14]
0bc68c  movbz r4,RL4
0bc68e  shl r4,#0x8
0bc690  mov [r8+#0xd2],r4
0bc694  LAB_0bc694: cmp r9,#0xcd82
0bc698  jmpr cc_NE,0x0bc6b0
0bc69a  movb RL4,[r9+#0x15]
0bc69e  movbz r4,RL4
0bc6a0  shl r4,#0x8
0bc6a2  mov [r8+#0xd2],r4
0bc6a6  jmpr cc_UC,0x0bc6b0
0bc6a8  LAB_0bc6a8: mov r4,[r8+#0xea]
0bc6ac  mov [r8+#0xd2],r4
0bc6b0  LAB_0bc6b0: cmp r9,#0xcd82
0bc6b4  jmpr cc_NE,0x0bc702
0bc6b6  mov r4,[r8+#0x34]
0bc6ba  cmp r4,#0x1
0bc6bc  jmpr cc_NE,0x0bc702
0bc6be  jnb 0xfd42.0xd,0x0bc6e8
0bc6c2  jnb 0xfd40.0x8,0x0bc6e8
0bc6c6  movb RL6,#0x1
0bc6c8  mov r12,#0x6f86
0bc6cc  movbz r13,0xe1ae
0bc6d0  calls 0x09836c
0bc6d4  movbz r4,RL4
0bc6d6  movb RL5,[r9+#0x14]
0bc6da  movbz r5,RL5
0bc6dc  mulu r4,r5
0bc6de  mov r4,0xfe0e
0bc6e2  mov [r8+#0xd2],r4
0bc6e6  jmpr cc_UC,0x0bc702
0bc6e8  LAB_0bc6e8: jnb 0xfd42.0x5,0x0bc6f0
0bc6ec  jnb 0xfd42.0xd,0x0bc6f8
0bc6f0  LAB_0bc6f0: jnb 0xfd42.0x6,0x0bc702
0bc6f4  jb 0xfd40.0x8,0x0bc702
0bc6f8  LAB_0bc6f8: mov r4,[r8+#0xd4]
0bc6fc  mov [r8+#0xd2],r4
0bc700  movb RL6,#0x1
0bc702  LAB_0bc702: bmov 0xfd42.0x5,0xfd42.0xd
0bc706  bmov 0xfd42.0x6,0xfd40.0x8
0bc70a  cmpb RL6,#0x0
0bc70c  jmpa cc_EQ,0x0bc920
0bc710  cmp r8,#0xcb7e
0bc714  jmpa cc_NE,0x0bc818
0bc718  mov r4,0xcb6a
0bc71c  cmp r4,0xfb62
0bc720  jmpr cc_NE,0x0bc72c
0bc722  mov r5,0xcc50
0bc726  cmp r5,0xfb64
0bc72a  jmpr cc_EQ,0x0bc768
0bc72c  LAB_0bc72c: mov r4,0xcb6a
0bc730  cmp r4,#0x5
0bc732  jmpr cc_C,0x0bc818
0bc734  mov 0xfb62,r4
0bc738  mov r5,0xcc50
0bc73c  mov 0xfb64,r5
0bc740  movb 0xf5a8,0xff1c
0bc744  cmp r4,#0x16e
0bc748  jmpr cc_C,0x0bc7d8
0bc74a  mov r4,#0x3600
0bc74e  mov r5,#0x16e
0bc752  mov r10,0xcb6a
0bc756  mov r11,#0x0
0bc758  calls 0x0df60a
0bc75c  sub r4,#0x1
0bc75e  mov 0xfb60,r4
0bc762  movb 0xf5a9,0xff1c
0bc766  jmpr cc_UC,0x0bc7f4
0bc768  LAB_0bc768: movb RL4,0xf5a8
0bc76c  cmpb RL4,#0x0
0bc76e  jmpr cc_EQ,0x0bc790
0bc770  mov r4,0xfb60
0bc774  add r4,#0x1
0bc776  mov r2,0xcc50
0bc77a  mulu r4,r2
0bc77c  mov r5,0xfe0c
0bc780  mov r4,0xfe0e
0bc784  mov r4,r5
0bc786  mov r5,0xff1c
0bc78a  mov 0xfb5e,r4
0bc78e  jmpr cc_UC,0x0bc818
0bc790  LAB_0bc790: movb RL4,0xf5ab
0bc794  cmpb RL4,#0x0
0bc796  jmpr cc_EQ,0x0bc7b8
0bc798  mov r4,0xfb60
0bc79c  add r4,#0x1
0bc79e  mov r2,0xcc50
0bc7a2  mulu r4,r2
0bc7a4  mov r5,0xfe0c
0bc7a8  mov r4,0xfe0e
0bc7ac  mov r4,r5
0bc7ae  mov r5,0xff1c
0bc7b2  mov 0xfb5c,r4
0bc7b6  jmpr cc_UC,0x0bc818
0bc7b8  LAB_0bc7b8: mov r4,0xfb60
0bc7bc  add r4,#0x1
0bc7be  mov r2,0xcc50
0bc7c2  mulu r4,r2
0bc7c4  mov r5,0xfe0c
0bc7c8  mov r4,0xfe0e
0bc7cc  mov r4,r5
0bc7ce  mov r5,0xff1c
0bc7d2  mov 0xfb66,r4
0bc7d6  jmpr cc_UC,0x0bc818
0bc7d8  LAB_0bc7d8: mov r4,#0xb8d8
0bc7dc  mov r5,#0x5
0bc7de  mov r10,0xcb6a
0bc7e2  mov r11,#0x0
0bc7e4  calls 0x0df60a
0bc7e8  sub r4,#0x1
0bc7ea  mov 0xfb60,r4
0bc7ee  movb RL4,#0x1
0bc7f0  movb 0xf5a9,RL4
0bc7f4  LAB_0bc7f4: mov r4,0xfb60
0bc7f8  add r4,#0x1
0bc7fa  mov r2,0xcc50
0bc7fe  mulu r4,r2
0bc800  mov r5,0xfe0c
0bc804  mov r4,0xfe0e
0bc808  mov r4,r5
0bc80a  mov r5,0xff1c
0bc80e  mov 0xfb5e,r4
0bc812  movb RL4,#0x1
0bc814  movb 0xf5a8,RL4
0bc818  LAB_0bc818: cmp r8,#0xcc94
0bc81c  jmpa cc_NE,0x0bc920
0bc820  mov r4,0xcb6a
0bc824  cmp r4,0xfb78
0bc828  jmpr cc_NE,0x0bc834
0bc82a  mov r5,0xcd66
0bc82e  cmp r5,0xfb7a
0bc832  jmpr cc_EQ,0x0bc8b2
0bc834  LAB_0bc834: mov r4,0xcb6a
0bc838  cmp r4,#0x5
0bc83a  jmpr cc_C,0x0bc920
0bc83c  mov 0xfb78,r4
0bc840  mov r5,0xcd66
0bc844  mov 0xfb7a,r5
0bc848  movb 0xf5ad,0xff1c
0bc84c  cmp r4,#0x16e
0bc850  jmpr cc_C,0x0bc870
0bc852  mov r4,#0x3600
0bc856  mov r5,#0x16e
0bc85a  mov r10,0xcb6a
0bc85e  mov r11,#0x0
0bc860  calls 0x0df60a
0bc864  sub r4,#0x1
0bc866  mov 0xfb76,r4
0bc86a  movb 0xf5ae,0xff1c
0bc86e  jmpr cc_UC,0x0bc88c
0bc870  LAB_0bc870: mov r4,#0xb8d8
0bc874  mov r5,#0x5
0bc876  mov r10,0xcb6a
0bc87a  mov r11,#0x0
0bc87c  calls 0x0df60a
0bc880  sub r4,#0x1
0bc882  mov 0xfb76,r4
0bc886  movb RL4,#0x1
0bc888  movb 0xf5ae,RL4
0bc88c  LAB_0bc88c: mov r4,0xfb76
0bc890  add r4,#0x1
0bc892  mov r2,0xcd66
0bc896  mulu r4,r2
0bc898  mov r5,0xfe0c
0bc89c  mov r4,0xfe0e
0bc8a0  mov r4,r5
0bc8a2  mov r5,0xff1c
0bc8a6  mov 0xfb74,r4
0bc8aa  movb RL4,#0x1
0bc8ac  movb 0xf5ad,RL4
0bc8b0  jmpr cc_UC,0x0bc920
0bc8b2  LAB_0bc8b2: movb RL4,0xf5ad
0bc8b6  cmpb RL4,#0x0
0bc8b8  jmpr cc_EQ,0x0bc8da
0bc8ba  mov r4,0xfb76
0bc8be  add r4,#0x1
0bc8c0  mov r2,0xcd66
0bc8c4  mulu r4,r2
0bc8c6  mov r5,0xfe0c
0bc8ca  mov r4,0xfe0e
0bc8ce  mov r4,r5
0bc8d0  mov r5,0xff1c
0bc8d4  mov 0xfb74,r4
0bc8d8  jmpr cc_UC,0x0bc920
0bc8da  LAB_0bc8da: movb RL4,0xf5b0
0bc8de  cmpb RL4,#0x0
0bc8e0  jmpr cc_EQ,0x0bc902
0bc8e2  mov r4,0xfb76
0bc8e6  add r4,#0x1
0bc8e8  mov r2,0xcd66
0bc8ec  mulu r4,r2
0bc8ee  mov r5,0xfe0c
0bc8f2  mov r4,0xfe0e
0bc8f6  mov r4,r5
0bc8f8  mov r5,0xff1c
0bc8fc  mov 0xfb72,r4
0bc900  jmpr cc_UC,0x0bc920
0bc902  LAB_0bc902: mov r4,0xfb76
0bc906  add r4,#0x1
0bc908  mov r2,0xcd66
0bc90c  mulu r4,r2
0bc90e  mov r5,0xfe0c
0bc912  mov r4,0xfe0e
0bc916  mov r4,r5
0bc918  mov r5,0xff1c
0bc91c  mov 0xfb7c,r4
0bc920  LAB_0bc920: mov r6,[r0+]
0bc922  mov r8,[r0+]
0bc924  mov r9,[r0+]
0bc926  rets
*/
