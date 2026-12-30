// knk_retard_adapt_ch1 @ 0c2372  (682 bytes)

/* Sensor-1 per-cyl knock retard (0xE216), consecutive knock count (0xE212), recovery timer
   (0xCE10), and NVM learned retard (0xE790 via 09aa26) gated by v_knk_flags_a.11 &
   v_knk_rpm_grad_filt */

void knk_retard_adapt_ch1(void)

{
  ushort uVar1;
  short sVar2;
  char cVar3;
  byte bVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  
  uVar1 = v_knk_rpm_grad_filt;
  if (DAT_0f1ad4 < uVar1) {
    DAT_00ce0c = DAT_0f1ad0;
    (&DAT_00e212)[v_knk_cyl_idx] = 0;
  }
  uVar1 = v_knk_flags_a;
  if ((uVar1 & 0x80) == 0) {
    uVar1 = v_knk_flags_a;
    if (((uVar1 & 0x800) == 0) || (sVar2 = DAT_00ce0c, sVar2 != 0)) {
      uVar1 = v_knk_flags_a;
      if ((((uVar1 & 0x800) == 0) && ((&v_knk_recov_tmrs)[v_knk_cyl_idx] == 0)) &&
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
        uVar5 = lib_sub_sat_u8((&v_knk_fast_ret)[v_knk_cyl_idx],DAT_0f1ac9);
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
    DAT_00ce0e = DAT_0f1af2;
  }
  uVar1 = v_knk_flags_a;
  if ((uVar1 & 0x80) == 0) {
    uVar1 = v_knk_flags_a;
    if (((((uVar1 & 0x800) == 0) ||
         ((DAT_0f227d != '\0' && ((DAT_0f227d == '\0' || (cVar3 = v_knk_ret_step, cVar3 == '\0')))))
         ) || (uVar1 = v_knk_flags_a, (uVar1 & 0x2000) == 0)) || (sVar2 = DAT_00ce0e, sVar2 != 0)) {
      if ((((((&DAT_00ce18)[v_knk_cyl_idx] == 0) &&
            (uVar1 = v_knk_rpm_grad_filt, uVar1 < DAT_0f1aee)) &&
           ((&v_knk_adapt_ret)[v_knk_cyl_idx] != '\0')) &&
          (((DAT_0f227d != '\0' &&
            ((cVar3 = v_knk_ret_step, cVar3 == '\0' || (uVar1 = v_knk_flags_a, (uVar1 & 0x800) == 0)
             ))) || ((DAT_0f227d == '\0' && (uVar1 = v_knk_flags_a, (uVar1 & 0x800) == 0)))))) &&
         (uVar1 = v_knk_flags_a, (uVar1 & 0x2000) != 0)) {
        uVar1 = v_knk_flags_b;
        v_knk_flags_b = uVar1 | 0x20;
        uVar5 = v_rpm_u8;
        uVar6 = lib_step1d_u16_x8(0x7218,uVar5);
        (&DAT_00ce18)[v_knk_cyl_idx] = uVar6;
        uVar5 = lib_sub_sat_u8((&v_knk_adapt_ret)[v_knk_cyl_idx],DAT_0f1aeb);
        sys_ram_csum_write_u8(v_knk_cyl_idx + 0xe790,uVar5);
      }
    }
    else {
      if (*(byte *)((uint3)(v_knk_cyl_idx + 0xe790 & 0x3fff) + 0xf0000) <
          *(byte *)(v_knk_cyl_idx + 0xe216)) {
        sys_ram_csum_write_u8(v_knk_cyl_idx + 0xe790,(&v_knk_fast_ret)[v_knk_cyl_idx]);
      }
      else {
        bVar4 = v_knk_ret_step;
        uVar5 = lib_add_sat_u8((&v_knk_adapt_ret)[v_knk_cyl_idx],
                               (ushort)bVar4 * (ushort)DAT_0f1ae9 >> 8);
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
  bVar4 = DAT_00e21c;
  if (bVar4 <= *(byte *)((uint3)(v_knk_cyl_idx + 0xe790 & 0x3fff) + 0xf0000)) {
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
0c2372  mov [-r0],r7
0c2374  mov [-r0],r6
0c2376  mov r4,0xcdfa
0c237a  cmp r4,0x1ad4
0c237e  jmpr cc_ULE,0x0c2392
0c2380  mov r5,0x1ad0
0c2384  mov 0xce0c,r5
0c2388  movb RL4,#0x0
0c238a  movbz r2,0xf429
0c238e  movb [r2+#0xe212],RL4
0c2392  LAB_0c2392: jnb 0xfd46.0x7,0x0c239a
0c2396  jmpa cc_UC,0x0c2496
0c239a  LAB_0c239a: jnb 0xfd46.0xb,0x0c240e
0c239e  mov r4,0xce0c
0c23a2  cmp r4,#0x0
0c23a4  jmpr cc_NE,0x0c240e
0c23a6  mov r6,#0xe212
0c23aa  movbz r5,0xf429
0c23ae  add r6,r5
0c23b0  movb RL4,[r6]
0c23b2  cmpb RL4,#0x4
0c23b4  jmpr cc_NC,0x0c23bc
0c23b6  movb RL4,[r6]
0c23b8  addb RL4,#0x1
0c23ba  movb [r6],RL4
0c23bc  LAB_0c23bc: calla cc_UC,0x0c1e28
0c23c0  movbz r4,0xf429
0c23c4  movb RL5,[r4+#0xe216]
0c23c8  movbz r12,RL5
0c23ca  movbz r13,0xe211
0c23ce  calls 0x09853e
0c23d2  mov r6,#0xe216
0c23d6  movbz r5,0xf429
0c23da  add r6,r5
0c23dc  movb [r6],RL4
0c23de  movb RL4,[r6]
0c23e0  cmpb RL4,0x1a8b
0c23e4  jmpr cc_ULE,0x0c23ea
0c23e6  movb [r6],0x1a8b
0c23ea  LAB_0c23ea: movbz r4,0xf429
0c23ee  movb RL5,[r4+#0xe212]
0c23f2  movb 0xe21a,RL5
0c23f6  mov r12,#0x7210
0c23fa  movbz r13,RL5
0c23fc  calls 0x098332
0c2400  movbz r5,0xf429
0c2404  shl r5,#0x1
0c2406  mov [r5+#0xce10],r4
0c240a  bset 0xfd48.0x5
0c240c  jmpr cc_UC,0x0c2496
0c240e  LAB_0c240e: jb 0xfd46.0xb,0x0c2496
0c2412  movbz r4,0xf429
0c2416  shl r4,#0x1
0c2418  mov r5,[r4+#0xce10]
0c241c  cmp r5,#0x0
0c241e  jmpr cc_NE,0x0c2496
0c2420  movbz r4,0xf429
0c2424  movb RL5,[r4+#0xe216]
0c2428  cmpb RL5,#0x0
0c242a  jmpr cc_EQ,0x0c2496
0c242c  bset 0xfd48.0x5
0c242e  mov r4,0xcdfa
0c2432  cmp r4,0x1ace
0c2436  jmpr cc_NC,0x0c245a
0c2438  movbz r5,0xf429
0c243c  movb RL4,[r5+#0xe212]
0c2440  movb 0xe21a,RL4
0c2444  mov r12,#0x7210
0c2448  movbz r13,RL4
0c244a  calls 0x098332
0c244e  movbz r5,0xf429
0c2452  shl r5,#0x1
0c2454  mov [r5+#0xce10],r4
0c2458  jmpr cc_UC,0x0c2468
0c245a  LAB_0c245a: mov r4,0x1acc
0c245e  movbz r5,0xf429
0c2462  shl r5,#0x1
0c2464  mov [r5+#0xce10],r4
0c2468  LAB_0c2468: movbz r4,0xf429
0c246c  movb RL5,[r4+#0xe216]
0c2470  movbz r12,RL5
0c2472  movbz r13,0x1ac9
0c2476  calls 0x099064
0c247a  mov r6,#0xe216
0c247e  movbz r5,0xf429
0c2482  add r6,r5
0c2484  movb [r6],RL4
0c2486  movb RL4,[r6]
0c2488  cmpb RL4,#0x0
0c248a  jmpr cc_NE,0x0c2496
0c248c  movb RL4,#0x0
0c248e  movbz r5,0xf429
0c2492  movb [r5+#0xe212],RL4
0c2496  LAB_0c2496: mov r4,0xcdfa
0c249a  cmp r4,0x1af6
0c249e  jmpr cc_ULE,0x0c24a8
0c24a0  mov r5,0x1af2
0c24a4  mov 0xce0e,r5
0c24a8  LAB_0c24a8: jnb 0xfd46.0x7,0x0c24b0
0c24ac  jmpa cc_UC,0x0c25e8
0c24b0  LAB_0c24b0: jnb 0xfd46.0xb,0x0c2566
0c24b4  movb RL4,0x227d
0c24b8  cmpb RL4,#0x0
0c24ba  jmpr cc_EQ,0x0c24c8
0c24bc  cmpb RL4,#0x0
0c24be  jmpr cc_EQ,0x0c2566
0c24c0  movb RL5,0xe211
0c24c4  cmpb RL5,#0x0
0c24c6  jmpr cc_EQ,0x0c2566
0c24c8  LAB_0c24c8: jnb 0xfd46.0xd,0x0c2566
0c24cc  mov r4,0xce0e
0c24d0  cmp r4,#0x0
0c24d2  jmpr cc_NE,0x0c2566
0c24d4  mov r6,#0xe790
0c24d8  movbz r5,0xf429
0c24dc  add r6,r5
0c24de  movb RL4,[r6]
0c24e0  mov r2,#0xe216
0c24e4  movbz r5,0xf429
0c24e8  add r2,r5
0c24ea  cmpb RL4,[r2]
0c24ec  jmpr cc_NC,0x0c2500
0c24ee  mov r12,r6
0c24f0  movbz r4,0xf429
0c24f4  movb RL5,[r4+#0xe216]
0c24f8  movbz r13,RL5
0c24fa  calls 0x09aa26
0c24fe  jmpr cc_UC,0x0c2530
0c2500  LAB_0c2500: movbz r4,0xf429
0c2504  movb RL5,[r4+#0xe790]
0c2508  movbz r12,RL5
0c250a  movbz r4,0xe211
0c250e  movbz r5,0x1ae9
0c2512  mul r4,r5
0c2514  mov r4,0xfe0e
0c2518  shr r4,#0x8
0c251a  movbz r13,RL4
0c251c  calls 0x09853e
0c2520  movbz r13,RL4
0c2522  mov r12,#0xe790
0c2526  movbz r4,0xf429
0c252a  add r12,r4
0c252c  calls 0x09aa26
0c2530  LAB_0c2530: mov r6,#0xe790
0c2534  movbz r4,0xf429
0c2538  add r6,r4
0c253a  movb RL4,[r6]
0c253c  cmpb RL4,0x1a8c
0c2540  jmpr cc_ULE,0x0c254c
0c2542  mov r12,r6
0c2544  movbz r13,0x1a8c
0c2548  calls 0x09aa26
0c254c  LAB_0c254c: mov r12,#0x7218
0c2550  movbz r13,0xe2c0
0c2554  calls 0x098332
0c2558  movbz r5,0xf429
0c255c  shl r5,#0x1
0c255e  mov [r5+#0xce18],r4
0c2562  bset 0xfd48.0x5
0c2564  jmpr cc_UC,0x0c25e8
0c2566  LAB_0c2566: movbz r4,0xf429
0c256a  shl r4,#0x1
0c256c  mov r5,[r4+#0xce18]
0c2570  cmp r5,#0x0
0c2572  jmpr cc_NE,0x0c25e8
0c2574  mov r4,0xcdfa
0c2578  cmp r4,0x1aee
0c257c  jmpr cc_NC,0x0c25e8
0c257e  movbz r5,0xf429
0c2582  movb RL4,[r5+#0xe790]
0c2586  cmpb RL4,#0x0
0c2588  jmpr cc_EQ,0x0c25e8
0c258a  movb RL4,0x227d
0c258e  cmpb RL4,#0x0
0c2590  jmpr cc_EQ,0x0c259e
0c2592  movb RL5,0xe211
0c2596  cmpb RL5,#0x0
0c2598  jmpr cc_EQ,0x0c25aa
0c259a  jnb 0xfd46.0xb,0x0c25aa
0c259e  LAB_0c259e: movb RL4,0x227d
0c25a2  cmpb RL4,#0x0
0c25a4  jmpr cc_NE,0x0c25e8
0c25a6  jb 0xfd46.0xb,0x0c25e8
0c25aa  LAB_0c25aa: jnb 0xfd46.0xd,0x0c25e8
0c25ae  bset 0xfd48.0x5
0c25b0  mov r12,#0x7218
0c25b4  movbz r13,0xe2c0
0c25b8  calls 0x098332
0c25bc  movbz r5,0xf429
0c25c0  shl r5,#0x1
0c25c2  mov [r5+#0xce18],r4
0c25c6  movbz r4,0xf429
0c25ca  movb RL5,[r4+#0xe790]
0c25ce  movbz r12,RL5
0c25d0  movbz r13,0x1aeb
0c25d4  calls 0x099064
0c25d8  movbz r13,RL4
0c25da  mov r12,#0xe790
0c25de  movbz r4,0xf429
0c25e2  add r12,r4
0c25e4  calls 0x09aa26
0c25e8  LAB_0c25e8: mov r6,#0xe790
0c25ec  movbz r4,0xf429
0c25f0  add r6,r4
0c25f2  movb RL4,[r6]
0c25f4  cmpb RL4,0xe21c
0c25f8  jmpr cc_NC,0x0c25fe
0c25fa  jmpr cc_UC,0x0c25fc
0c25fc  LAB_0c25fc: jmpr cc_UC,0x0c2602
0c25fe  LAB_0c25fe: movb 0xe21c,[r6]
0c2602  LAB_0c2602: movb RL4,0xf429
0c2606  cmpb RL4,#0x3
0c2608  jmpr cc_NE,0x0c2616
0c260a  movb RL5,0xe21c
0c260e  movb 0xe21b,RL5
0c2612  movb 0xe21c,0xff1c
0c2616  LAB_0c2616: mov r6,[r0+]
0c2618  mov r7,[r0+]
0c261a  ret
*/
