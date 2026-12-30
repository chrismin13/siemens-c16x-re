// lam_stat_filter_100ms @ 0c4f3e  (406 bytes)

/* 100 ms (0c49ce) PT1 filters lambda PI mean (0xCE9A), RPM (0xD030), and air charge (0xD032) for
   post-cat & catalyst monitors */

void lam_stat_filter_100ms(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined2 uVar5;
  ushort uVar6;
  
  sVar1 = v_lam_bank_ptr;
  uVar6 = v_eng_state_flags;
  if (((uVar6 & 0x8000) == 0) || (uVar6 = DAT_00fdaa, (uVar6 & 0x1000) == 0)) {
    uVar3 = v_rpm_u16;
    DAT_00d030 = uVar3;
    uVar3 = v_air_charge;
    DAT_00d032 = uVar3;
    uVar3 = DAT_00ce30;
    DAT_00ce9a = uVar3;
    return;
  }
  uVar6 = sVar1 + 0x72;
  uVar3 = lib_lerp_s16(*(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0xf0000),
                       *(undefined2 *)((uint3)(sVar1 + 8U & 0x3fff) + 0xf0000),DAT_0f1b16);
  *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0xf0000) = uVar3;
  uVar4 = lib_absdiff_s16(*(undefined2 *)((uint3)(sVar1 + 8U & 0x3fff) + 0xf0000),
                          *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0xf0000));
  if (DAT_0f1b1c <= uVar4) {
    *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0xf0000) =
         *(undefined2 *)((uint3)(sVar1 + 8U & 0x3fff) + 0xf0000);
  }
  uVar6 = v_lam_flags_a;
  if ((uVar6 & 8) == 0) {
    uVar3 = DAT_00d030;
    uVar5 = v_rpm_u16;
    uVar3 = lib_lerp_u16(uVar3,uVar5,DAT_0f1c9a);
    DAT_00d030 = uVar3;
    uVar3 = DAT_00d032;
    uVar5 = v_air_charge;
    uVar5 = lib_lerp_u16(uVar3,uVar5,DAT_0f1b58);
    DAT_00d032 = uVar5;
    uVar3 = v_air_charge;
    uVar6 = lib_absdiff_u16(uVar3,uVar5);
    if (uVar6 < DAT_0f1b6e) {
      uVar6 = v_lam_flags_a;
      v_lam_flags_a = uVar6 | 0x40;
    }
    else {
      uVar3 = v_air_charge;
      DAT_00d032 = uVar3;
      uVar6 = v_lam_flags_a;
      v_lam_flags_a = uVar6 & 0xffbf;
    }
    uVar5 = v_rpm_u16;
    uVar3 = DAT_00d030;
    uVar6 = lib_absdiff_u16(uVar5,uVar3);
    if (DAT_0f1cc4 <= uVar6) {
      uVar3 = v_rpm_u16;
      DAT_00d030 = uVar3;
      uVar6 = v_lam_flags_a;
      v_lam_flags_a = uVar6 & 0xffbf;
    }
  }
  uVar6 = PSW;
  if ((uVar6 & 2) == 0) {
    *(undefined2 *)((uint3)(sVar1 + 0x74U & 0x3fff) + 0xf0000) = 0;
  }
  else {
    uVar6 = sVar1 + 0x74;
    if (*(ushort *)((uint3)(uVar6 & 0x3fff) + 0xf0000) <= DAT_0f1b80) {
      uVar3 = v_air_maf_pi_ref;
      uVar3 = lib_mul_u16_shr16(uVar3,0x7ff);
      uVar3 = lib_add_sat_u16(*(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0xf0000),uVar3);
      *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0xf0000) = uVar3;
    }
  }
  if (DAT_0f2044 <= DAT_0f2042) {
    uVar3 = v_lam_flags_a;
    uVar6 = PSW;
    if ((uVar6 & 2) != 0) {
      uVar2 = DAT_00e33c;
      uVar4 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar1 + 0x78U & 0x3fff) + 0xf0000),uVar2);
      uVar6 = sVar1 + 0x76;
      *(char *)((uint3)(uVar6 & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(uVar6 & 0x3fff) + 0xf0000) + '\x01';
      if (DAT_0f2036._1_1_ <= *(byte *)((uint3)(uVar6 & 0x3fff) + 0xf0000)) {
        *(undefined1 *)((uint3)(uVar6 & 0x3fff) + 0xf0000) = 0;
        uVar4 = lib_sub_sat_u16(uVar4,(undefined1)DAT_0f2036);
      }
      if (uVar4 < DAT_0f2044) {
        uVar6 = v_lam_sw_flags;
        v_lam_sw_flags = uVar6 & 0xffef;
      }
      else if ((DAT_0f2042 < uVar4) || (uVar6 = v_lam_sw_flags, (uVar6 & 0x10) != 0)) {
        uVar6 = v_lam_sw_flags;
        v_lam_sw_flags = uVar6 | 0x10;
      }
      *(ushort *)((uint3)(sVar1 + 0x78U & 0x3fff) + 0xf0000) = uVar4;
      goto LAB_0c50a8;
    }
  }
  *(undefined2 *)((uint3)(sVar1 + 0x78U & 0x3fff) + 0xf0000) = 0;
  uVar6 = v_lam_sw_flags;
  v_lam_sw_flags = uVar6 & 0xffef;
  *(undefined1 *)((uint3)(sVar1 + 0x76U & 0x3fff) + 0xf0000) = 0;
LAB_0c50a8:
  uVar3 = v_lam_flags_a;
  uVar3 = v_lam_sw_flags;
  uVar4 = PSW;
  uVar6 = v_lam_sw_flags;
  v_lam_sw_flags = uVar6 & 0xfffd | uVar4 & 2;
  return;
}


/* ---- disassembly ----
0c4f3e  mov [-r0],r9
0c4f40  mov [-r0],r8
0c4f42  mov [-r0],r7
0c4f44  mov [-r0],r6
0c4f46  mov r8,0xd008
0c4f4a  jb 0xfd30.0xf,0x0c4f52
0c4f4e  jmpa cc_UC,0x0c50b2
0c4f52  LAB_0c4f52: jb 0xfdaa.0xc,0x0c4f5a
0c4f56  jmpa cc_UC,0x0c50b2
0c4f5a  LAB_0c4f5a: mov r6,r8
0c4f5c  add r6,#0x72
0c4f60  mov r12,[r6]
0c4f62  mov r4,r8
0c4f64  add r4,#0x8
0c4f68  mov r13,[r4]
0c4f6a  mov r14,0x1b16
0c4f6e  calls 0x0985e2
0c4f72  mov [r6],r4
0c4f74  mov r12,[r8+#0x8]
0c4f78  mov r13,[r6]
0c4f7a  calls 0x09905a
0c4f7e  mov r7,r4
0c4f80  cmp r7,0x1b1c
0c4f84  jmpr cc_NC,0x0c4f8a
0c4f86  bset r9.0x0
0c4f88  jmpr cc_UC,0x0c4f92
0c4f8a  LAB_0c4f8a: mov r4,[r8+#0x8]
0c4f8e  mov [r6],r4
0c4f90  bclr r9.0x0
0c4f92  LAB_0c4f92: jb 0xfd4a.0x3,0x0c4ff8
0c4f96  mov r12,0xd030
0c4f9a  mov r13,0xd198
0c4f9e  mov r14,0x1c9a
0c4fa2  calls 0x098580
0c4fa6  mov 0xd030,r4
0c4faa  mov r12,0xd032
0c4fae  mov r13,0xd046
0c4fb2  mov r14,0x1b58
0c4fb6  calls 0x098580
0c4fba  mov 0xd032,r4
0c4fbe  mov r12,0xd046
0c4fc2  mov r13,r4
0c4fc4  calls 0x099070
0c4fc8  cmp r4,0x1b6e
0c4fcc  jmpr cc_NC,0x0c4fd2
0c4fce  bset 0xfd4a.0x6
0c4fd0  jmpr cc_UC,0x0c4fdc
0c4fd2  LAB_0c4fd2: mov r4,0xd046
0c4fd6  mov 0xd032,r4
0c4fda  bclr 0xfd4a.0x6
0c4fdc  LAB_0c4fdc: mov r12,0xd198
0c4fe0  mov r13,0xd030
0c4fe4  calls 0x099070
0c4fe8  cmp r4,0x1cc4
0c4fec  jmpr cc_C,0x0c4ff8
0c4fee  mov r4,0xd198
0c4ff2  mov 0xd030,r4
0c4ff6  bclr 0xfd4a.0x6
0c4ff8  LAB_0c4ff8: bcmp r9.0x0,0xfd4a.0x6
0c4ffc  jnb 0xff10.0x1,0x0c5030
0c5000  mov r6,r8
0c5002  add r6,#0x74
0c5006  mov r4,[r6]
0c5008  cmp r4,0x1b80
0c500c  jmpr cc_UGT,0x0c5036
0c500e  mov r12,0xd0da
0c5012  mov r13,#0x7ff
0c5016  calls 0x098c20
0c501a  mov r13,r4
0c501c  mov r12,[r6]
0c501e  calls 0x09854e
0c5022  mov [r6],r4
0c5024  mov r4,[r6]
0c5026  cmp r4,0x1b80
0c502a  jmpr cc_UGT,0x0c5036
0c502c  bclr r9.0x0
0c502e  jmpr cc_UC,0x0c5036
0c5030  LAB_0c5030: mov r4,#0x0
0c5032  mov [r8+#0x74],r4
0c5036  LAB_0c5036: mov r4,0x2044
0c503a  cmp r4,0x2042
0c503e  jmpr cc_UGT,0x0c509a
0c5040  bcmp r9.0x0,0xfd4a.0x6
0c5044  jnb 0xff10.0x1,0x0c509a
0c5048  mov r6,r8
0c504a  add r6,#0x78
0c504e  mov r12,[r6]
0c5050  movbz r13,0xe33c
0c5054  calls 0x09854e
0c5058  mov r7,r4
0c505a  mov r1,r8
0c505c  add r1,#0x76
0c5060  movb RL4,[r1]
0c5062  addb RL4,#0x1
0c5064  movb [r1],RL4
0c5066  movb RL4,[r1]
0c5068  cmpb RL4,0x2037
0c506c  jmpr cc_C,0x0c507e
0c506e  movb RL4,#0x0
0c5070  movb [r1],RL4
0c5072  mov r12,r7
0c5074  movbz r13,0x2036
0c5078  calls 0x09909e
0c507c  mov r7,r4
0c507e  LAB_0c507e: cmp r7,0x2044
0c5082  jmpr cc_C,0x0c5094
0c5084  cmp r7,0x2042
0c5088  jmpr cc_UGT,0x0c508e
0c508a  jnb 0xfdb2.0x4,0x0c5096
0c508e  LAB_0c508e: bclr r9.0x0
0c5090  bset 0xfdb2.0x4
0c5092  jmpr cc_UC,0x0c5096
0c5094  LAB_0c5094: bclr 0xfdb2.0x4
0c5096  LAB_0c5096: mov [r6],r7
0c5098  jmpr cc_UC,0x0c50a8
0c509a  LAB_0c509a: mov r4,#0x0
0c509c  mov [r8+#0x78],r4
0c50a0  bclr 0xfdb2.0x4
0c50a2  movb RL4,#0x0
0c50a4  movb [r8+#0x76],RL4
0c50a8  LAB_0c50a8: bcmp r9.0x0,0xfd4a.0x6
0c50ac  bmov 0xfdb2.0x1,0xff10.0x1
0c50b0  jmpr cc_UC,0x0c50ca
0c50b2  LAB_0c50b2: mov r4,0xd198
0c50b6  mov 0xd030,r4
0c50ba  mov r5,0xd046
0c50be  mov 0xd032,r5
0c50c2  mov r2,0xce30
0c50c6  mov 0xce9a,r2
0c50ca  LAB_0c50ca: mov r6,[r0+]
0c50cc  mov r7,[r0+]
0c50ce  mov r8,[r0+]
0c50d0  mov r9,[r0+]
0c50d2  rets
*/
