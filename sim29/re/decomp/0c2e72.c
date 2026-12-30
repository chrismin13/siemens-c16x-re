// knk_retard_adapt_ch2 @ 0c2e72  (662 bytes)

/* Sensor-2 twin of 0c2372: updates per-cyl knock retard 0xE216, recovery timers 0xCE10/0xCE18, hold
   timers 0xCE24/0xCE26, and NVM learned retard 0xE790 */

void knk_retard_adapt_ch2(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  char cVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  
  uVar1 = v_knk_rpm_grad_filt;
  if (DAT_0f1ad4 < uVar1) {
    DAT_00ce24 = DAT_0f1ad2;
    (&DAT_00e212)[v_knk_cyl_idx] = 0;
  }
  uVar1 = v_knk_flags_a;
  if ((uVar1 & 0x80) == 0) {
    uVar1 = v_knk_flags_b;
    if (((uVar1 & 8) == 0) || (sVar2 = DAT_00ce24, sVar2 != 0)) {
      uVar1 = v_knk_flags_b;
      if ((((uVar1 & 8) == 0) && ((&v_knk_recov_tmrs)[v_knk_cyl_idx] == 0)) &&
         ((&v_knk_fast_ret)[v_knk_cyl_idx] != '\0')) {
        uVar1 = v_knk_flags_b;
        v_knk_flags_b = uVar1 | 0x20;
        uVar1 = v_knk_rpm_grad_filt;
        if (uVar1 < DAT_0f1ace) {
          DAT_00e21a = (&DAT_00e212)[v_knk_cyl_idx];
          uVar6 = lib_step1d_u16_x8(0x7210,(&DAT_00e212)[v_knk_cyl_idx]);
          (&v_knk_recov_tmrs)[v_knk_cyl_idx] = uVar6;
        }
        else {
          (&v_knk_recov_tmrs)[v_knk_cyl_idx] = DAT_0f1acc;
        }
        uVar5 = lib_sub_sat_u8((&v_knk_fast_ret)[v_knk_cyl_idx],DAT_0f1aca);
        uVar1 = (ushort)v_knk_cyl_idx;
        *(undefined1 *)((uint3)(uVar1 + 0xe216 & 0x3fff) + 0xf0000) = uVar5;
        if (*(char *)((uint3)(uVar1 + 0xe216 & 0x3fff) + 0xf0000) == '\0') {
          (&DAT_00e212)[v_knk_cyl_idx] = 0;
        }
      }
    }
    else {
      uVar1 = v_knk_cyl_idx + 0xe212;
      if (*(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) < 4) {
        *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
             *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + '\x01';
      }
      knk_retard_step_lookup();
      uVar5 = v_knk_ret_step;
      uVar5 = lib_add_sat_u8((&v_knk_fast_ret)[v_knk_cyl_idx],uVar5);
      uVar1 = v_knk_cyl_idx + 0xe216;
      *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = uVar5;
      if (DAT_0f1a8b < *(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000)) {
        *(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = DAT_0f1a8b;
      }
      DAT_00e21a = (&DAT_00e212)[v_knk_cyl_idx];
      uVar6 = lib_step1d_u16_x8(0x7210,(&DAT_00e212)[v_knk_cyl_idx]);
      (&v_knk_recov_tmrs)[v_knk_cyl_idx] = uVar6;
      uVar1 = v_knk_flags_b;
      v_knk_flags_b = uVar1 | 0x20;
    }
  }
  uVar1 = v_knk_rpm_grad_filt;
  if (DAT_0f1af6 < uVar1) {
    DAT_00ce26 = DAT_0f1af4;
  }
  uVar1 = v_knk_flags_a;
  if ((uVar1 & 0x80) == 0) {
    uVar1 = v_knk_flags_b;
    if ((((uVar1 & 8) == 0) || (uVar1 = v_knk_flags_a, (uVar1 & 0x2000) == 0)) ||
       (sVar2 = DAT_00ce26, sVar2 != 0)) {
      if ((((((&DAT_00ce18)[v_knk_cyl_idx] == 0) &&
            (uVar1 = v_knk_rpm_grad_filt, uVar1 < DAT_0f1aee)) &&
           ((&v_knk_adapt_ret)[v_knk_cyl_idx] != '\0')) &&
          (((DAT_0f227d != '\0' &&
            ((cVar4 = v_knk_ret_step, cVar4 == '\0' || (uVar1 = v_knk_flags_b, (uVar1 & 8) == 0))))
           || ((DAT_0f227d == '\0' && (uVar1 = v_knk_flags_b, (uVar1 & 8) == 0)))))) &&
         (uVar1 = v_knk_flags_a, (uVar1 & 0x2000) != 0)) {
        uVar1 = v_knk_flags_b;
        v_knk_flags_b = uVar1 | 0x20;
        uVar5 = v_rpm_u8;
        uVar6 = lib_step1d_u16_x8(0x7218,uVar5);
        (&DAT_00ce18)[v_knk_cyl_idx] = uVar6;
        uVar5 = lib_sub_sat_u8((&v_knk_adapt_ret)[v_knk_cyl_idx],DAT_0f1aec);
        sys_ram_csum_write_u8(v_knk_cyl_idx + 0xe790,uVar5);
      }
    }
    else {
      if (*(byte *)((uint3)(v_knk_cyl_idx + 0xe790 & 0x3fff) + 0xf0000) <
          *(byte *)(v_knk_cyl_idx + 0xe216)) {
        sys_ram_csum_write_u8(v_knk_cyl_idx + 0xe790,(&v_knk_fast_ret)[v_knk_cyl_idx]);
      }
      else {
        bVar3 = v_knk_ret_step;
        uVar5 = lib_add_sat_u8((&v_knk_adapt_ret)[v_knk_cyl_idx],
                               (ushort)bVar3 * (ushort)DAT_0f1aea >> 8);
        sys_ram_csum_write_u8(v_knk_cyl_idx + 0xe790,uVar5);
      }
      if (DAT_0f1a8c < *(byte *)((uint3)(v_knk_cyl_idx + 0xe790 & 0x3fff) + 0xf0000)) {
        sys_ram_csum_write_u8(v_knk_cyl_idx + 0xe790,DAT_0f1a8c);
      }
      uVar5 = v_rpm_u8;
      uVar6 = lib_step1d_u16_x8(0x7218,uVar5);
      (&DAT_00ce18)[v_knk_cyl_idx] = uVar6;
      uVar1 = v_knk_flags_b;
      v_knk_flags_b = uVar1 | 0x20;
    }
  }
  bVar3 = DAT_00e21c;
  if (bVar3 <= *(byte *)((uint3)(v_knk_cyl_idx + 0xe790 & 0x3fff) + 0xf0000)) {
    DAT_00e21c = *(undefined1 *)((uint3)(v_knk_cyl_idx + 0xe790 & 0x3fff) + 0xf0000);
  }
  if (v_knk_cyl_idx == 3) {
    uVar5 = DAT_00e21c;
    DAT_00e21b = uVar5;
    DAT_00e21c = 0;
  }
  return;
}


/* ---- disassembly ----
0c2e72  mov [-r0],r7
0c2e74  mov [-r0],r6
0c2e76  mov r4,0xcdfa
0c2e7a  cmp r4,0x1ad4
0c2e7e  jmpr cc_ULE,0x0c2e92
0c2e80  mov r5,0x1ad2
0c2e84  mov 0xce24,r5
0c2e88  movb RL4,#0x0
0c2e8a  movbz r2,0xf429
0c2e8e  movb [r2+#0xe212],RL4
0c2e92  LAB_0c2e92: jnb 0xfd46.0x7,0x0c2e9a
0c2e96  jmpa cc_UC,0x0c2f96
0c2e9a  LAB_0c2e9a: jnb 0xfd48.0x3,0x0c2f0e
0c2e9e  mov r4,0xce24
0c2ea2  cmp r4,#0x0
0c2ea4  jmpr cc_NE,0x0c2f0e
0c2ea6  mov r6,#0xe212
0c2eaa  movbz r5,0xf429
0c2eae  add r6,r5
0c2eb0  movb RL4,[r6]
0c2eb2  cmpb RL4,#0x4
0c2eb4  jmpr cc_NC,0x0c2ebc
0c2eb6  movb RL4,[r6]
0c2eb8  addb RL4,#0x1
0c2eba  movb [r6],RL4
0c2ebc  LAB_0c2ebc: calla cc_UC,0x0c1e28
0c2ec0  movbz r4,0xf429
0c2ec4  movb RL5,[r4+#0xe216]
0c2ec8  movbz r12,RL5
0c2eca  movbz r13,0xe211
0c2ece  calls 0x09853e
0c2ed2  mov r6,#0xe216
0c2ed6  movbz r5,0xf429
0c2eda  add r6,r5
0c2edc  movb [r6],RL4
0c2ede  movb RL4,[r6]
0c2ee0  cmpb RL4,0x1a8b
0c2ee4  jmpr cc_ULE,0x0c2eea
0c2ee6  movb [r6],0x1a8b
0c2eea  LAB_0c2eea: movbz r4,0xf429
0c2eee  movb RL5,[r4+#0xe212]
0c2ef2  movb 0xe21a,RL5
0c2ef6  mov r12,#0x7210
0c2efa  movbz r13,RL5
0c2efc  calls 0x098332
0c2f00  movbz r5,0xf429
0c2f04  shl r5,#0x1
0c2f06  mov [r5+#0xce10],r4
0c2f0a  bset 0xfd48.0x5
0c2f0c  jmpr cc_UC,0x0c2f96
0c2f0e  LAB_0c2f0e: jb 0xfd48.0x3,0x0c2f96
0c2f12  movbz r4,0xf429
0c2f16  shl r4,#0x1
0c2f18  mov r5,[r4+#0xce10]
0c2f1c  cmp r5,#0x0
0c2f1e  jmpr cc_NE,0x0c2f96
0c2f20  movbz r4,0xf429
0c2f24  movb RL5,[r4+#0xe216]
0c2f28  cmpb RL5,#0x0
0c2f2a  jmpr cc_EQ,0x0c2f96
0c2f2c  bset 0xfd48.0x5
0c2f2e  mov r4,0xcdfa
0c2f32  cmp r4,0x1ace
0c2f36  jmpr cc_NC,0x0c2f5a
0c2f38  movbz r5,0xf429
0c2f3c  movb RL4,[r5+#0xe212]
0c2f40  movb 0xe21a,RL4
0c2f44  mov r12,#0x7210
0c2f48  movbz r13,RL4
0c2f4a  calls 0x098332
0c2f4e  movbz r5,0xf429
0c2f52  shl r5,#0x1
0c2f54  mov [r5+#0xce10],r4
0c2f58  jmpr cc_UC,0x0c2f68
0c2f5a  LAB_0c2f5a: mov r4,0x1acc
0c2f5e  movbz r5,0xf429
0c2f62  shl r5,#0x1
0c2f64  mov [r5+#0xce10],r4
0c2f68  LAB_0c2f68: movbz r4,0xf429
0c2f6c  movb RL5,[r4+#0xe216]
0c2f70  movbz r12,RL5
0c2f72  movbz r13,0x1aca
0c2f76  calls 0x099064
0c2f7a  mov r6,#0xe216
0c2f7e  movbz r5,0xf429
0c2f82  add r6,r5
0c2f84  movb [r6],RL4
0c2f86  movb RL4,[r6]
0c2f88  cmpb RL4,#0x0
0c2f8a  jmpr cc_NE,0x0c2f96
0c2f8c  movb RL4,#0x0
0c2f8e  movbz r5,0xf429
0c2f92  movb [r5+#0xe212],RL4
0c2f96  LAB_0c2f96: mov r4,0xcdfa
0c2f9a  cmp r4,0x1af6
0c2f9e  jmpr cc_ULE,0x0c2fa8
0c2fa0  mov r5,0x1af4
0c2fa4  mov 0xce26,r5
0c2fa8  LAB_0c2fa8: jnb 0xfd46.0x7,0x0c2fb0
0c2fac  jmpa cc_UC,0x0c30d4
0c2fb0  LAB_0c2fb0: jnb 0xfd48.0x3,0x0c3052
0c2fb4  jnb 0xfd46.0xd,0x0c3052
0c2fb8  mov r4,0xce26
0c2fbc  cmp r4,#0x0
0c2fbe  jmpr cc_NE,0x0c3052
0c2fc0  mov r6,#0xe790
0c2fc4  movbz r5,0xf429
0c2fc8  add r6,r5
0c2fca  movb RL4,[r6]
0c2fcc  mov r2,#0xe216
0c2fd0  movbz r5,0xf429
0c2fd4  add r2,r5
0c2fd6  cmpb RL4,[r2]
0c2fd8  jmpr cc_NC,0x0c2fec
0c2fda  mov r12,r6
0c2fdc  movbz r4,0xf429
0c2fe0  movb RL5,[r4+#0xe216]
0c2fe4  movbz r13,RL5
0c2fe6  calls 0x09aa26
0c2fea  jmpr cc_UC,0x0c301c
0c2fec  LAB_0c2fec: movbz r4,0xf429
0c2ff0  movb RL5,[r4+#0xe790]
0c2ff4  movbz r12,RL5
0c2ff6  movbz r4,0xe211
0c2ffa  movbz r5,0x1aea
0c2ffe  mul r4,r5
0c3000  mov r4,0xfe0e
0c3004  shr r4,#0x8
0c3006  movbz r13,RL4
0c3008  calls 0x09853e
0c300c  movbz r13,RL4
0c300e  mov r12,#0xe790
0c3012  movbz r4,0xf429
0c3016  add r12,r4
0c3018  calls 0x09aa26
0c301c  LAB_0c301c: mov r6,#0xe790
0c3020  movbz r4,0xf429
0c3024  add r6,r4
0c3026  movb RL4,[r6]
0c3028  cmpb RL4,0x1a8c
0c302c  jmpr cc_ULE,0x0c3038
0c302e  mov r12,r6
0c3030  movbz r13,0x1a8c
0c3034  calls 0x09aa26
0c3038  LAB_0c3038: mov r12,#0x7218
0c303c  movbz r13,0xe2c0
0c3040  calls 0x098332
0c3044  movbz r5,0xf429
0c3048  shl r5,#0x1
0c304a  mov [r5+#0xce18],r4
0c304e  bset 0xfd48.0x5
0c3050  jmpr cc_UC,0x0c30d4
0c3052  LAB_0c3052: movbz r4,0xf429
0c3056  shl r4,#0x1
0c3058  mov r5,[r4+#0xce18]
0c305c  cmp r5,#0x0
0c305e  jmpr cc_NE,0x0c30d4
0c3060  mov r4,0xcdfa
0c3064  cmp r4,0x1aee
0c3068  jmpr cc_NC,0x0c30d4
0c306a  movbz r5,0xf429
0c306e  movb RL4,[r5+#0xe790]
0c3072  cmpb RL4,#0x0
0c3074  jmpr cc_EQ,0x0c30d4
0c3076  movb RL4,0x227d
0c307a  cmpb RL4,#0x0
0c307c  jmpr cc_EQ,0x0c308a
0c307e  movb RL5,0xe211
0c3082  cmpb RL5,#0x0
0c3084  jmpr cc_EQ,0x0c3096
0c3086  jnb 0xfd48.0x3,0x0c3096
0c308a  LAB_0c308a: movb RL4,0x227d
0c308e  cmpb RL4,#0x0
0c3090  jmpr cc_NE,0x0c30d4
0c3092  jb 0xfd48.0x3,0x0c30d4
0c3096  LAB_0c3096: jnb 0xfd46.0xd,0x0c30d4
0c309a  bset 0xfd48.0x5
0c309c  mov r12,#0x7218
0c30a0  movbz r13,0xe2c0
0c30a4  calls 0x098332
0c30a8  movbz r5,0xf429
0c30ac  shl r5,#0x1
0c30ae  mov [r5+#0xce18],r4
0c30b2  movbz r4,0xf429
0c30b6  movb RL5,[r4+#0xe790]
0c30ba  movbz r12,RL5
0c30bc  movbz r13,0x1aec
0c30c0  calls 0x099064
0c30c4  movbz r13,RL4
0c30c6  mov r12,#0xe790
0c30ca  movbz r4,0xf429
0c30ce  add r12,r4
0c30d0  calls 0x09aa26
0c30d4  LAB_0c30d4: mov r6,#0xe790
0c30d8  movbz r4,0xf429
0c30dc  add r6,r4
0c30de  movb RL4,[r6]
0c30e0  cmpb RL4,0xe21c
0c30e4  jmpr cc_NC,0x0c30ea
0c30e6  jmpr cc_UC,0x0c30e8
0c30e8  LAB_0c30e8: jmpr cc_UC,0x0c30ee
0c30ea  LAB_0c30ea: movb 0xe21c,[r6]
0c30ee  LAB_0c30ee: movb RL4,0xf429
0c30f2  cmpb RL4,#0x3
0c30f4  jmpr cc_NE,0x0c3102
0c30f6  movb RL5,0xe21c
0c30fa  movb 0xe21b,RL5
0c30fe  movb 0xe21c,0xff1c
0c3102  LAB_0c3102: mov r6,[r0+]
0c3104  mov r7,[r0+]
0c3106  ret
*/
