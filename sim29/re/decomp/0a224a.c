// kwp_mem_range_check @ 0a224a  (316 bytes)

/* Memory-range permission validator for KWP $23/$34/$35: scans 10-entry access map 0x91354
   (start32, end32, sec_mask, perm_flags), returns 0 if allowed or NRC 0x33/0x22/param_2 */

undefined4 kwp_mem_range_check(byte param_1,undefined2 param_2)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  char cVar5;
  byte bVar6;
  ushort uVar7;
  short sVar8;
  ushort uVar9;
  short sVar10;
  ushort uVar11;
  byte bVar12;
  bool bVar13;
  ushort uVar14;
  
  uVar14 = 0x5354;
  bVar13 = false;
  uVar2 = v_kwp_flags;
  v_kwp_flags = uVar2 & 0xfbff;
  uVar2 = DAT_00c116;
  sVar8 = DAT_00c118;
  uVar3 = DAT_00c11a;
  sVar10 = DAT_00c11c;
  DAT_00c110 = uVar2 + uVar3 + -1;
  DAT_00c112 = (sVar8 + sVar10 + (ushort)CARRY2(uVar2,uVar3)) - (ushort)(uVar2 + uVar3 == 0);
  bVar12 = 0;
  do {
    uVar2 = *(ushort *)((uint3)(uVar14 & 0x3fff) + 0xf0000);
    uVar3 = *(ushort *)((uint3)(uVar14 + 2 & 0x3fff) + 0xf0000);
    uVar7 = DAT_00c116;
    uVar9 = DAT_00c118;
    uVar11 = (uVar3 - uVar9) - (ushort)(uVar2 < uVar7);
    if (uVar11 == 0 && uVar2 == uVar7 || (uVar3 < uVar9 || uVar3 == uVar9 && uVar2 < uVar7)) {
      uVar2 = *(ushort *)((uint3)(uVar14 + 6 & 0x3fff) + 0xf0000);
      uVar3 = DAT_00c116;
      bVar1 = *(ushort *)((uint3)(uVar14 + 4 & 0x3fff) + 0xf0000) < uVar3;
      uVar3 = DAT_00c118;
      uVar11 = (uVar2 - uVar3) - (ushort)bVar1;
      if (uVar2 < uVar3 || uVar2 == uVar3 && bVar1) goto LAB_0a236e;
      uVar11 = (ushort)param_1;
      if ((*(byte *)((uint3)(uVar14 + 9 & 0x3fff) + 0xf0000) & param_1) != uVar11) break;
      bVar4 = *(byte *)((uint3)(uVar14 + 9 & 0x3fff) + 0xf0000) & (param_1 | 1);
      do {
        uVar2 = uVar14 + 9;
        uVar11 = (ushort)bVar4;
        if (uVar11 != (*(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & (param_1 | 1)))
        goto LAB_0a237e;
        if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0x10) == 0) {
          bVar13 = true;
        }
        bVar6 = v_kwp_sec_mask;
        if ((bVar6 & *(byte *)((uint3)(uVar14 + 8 & 0x3fff) + 0xf0000)) == 0) {
          param_2 = 0x33;
          uVar11 = 0;
          goto LAB_0a237e;
        }
        uVar3 = *(ushort *)((uint3)(uVar14 + 6 & 0x3fff) + 0xf0000);
        uVar11 = DAT_00c110;
        bVar1 = *(ushort *)((uint3)(uVar14 + 4 & 0x3fff) + 0xf0000) < uVar11;
        uVar7 = DAT_00c112;
        uVar11 = (uVar3 - uVar7) - (ushort)bVar1;
        if (uVar7 <= uVar3 && (uVar3 != uVar7 || !bVar1)) {
          if ((param_1 & 8) == 0) {
            param_2 = 0;
          }
          else if ((bVar4 & 1) == 0) {
            if (bVar13) {
              cVar5 = DAT_00c04f;
              if (cVar5 == '\x02') {
                param_2 = 0;
              }
              else {
                param_2 = 0x22;
              }
            }
            else {
              DAT_00c04f = 2;
              uVar14 = v_kwp_flags;
              v_kwp_flags = uVar14 | 0x100;
              param_2 = 0;
            }
          }
          else {
            uVar14 = v_kwp_flags;
            v_kwp_flags = uVar14 | 0x400;
            param_2 = 0;
          }
          goto LAB_0a237e;
        }
        if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 2) != 0) goto LAB_0a237e;
        bVar12 = bVar12 + 1;
        uVar14 = uVar14 + 10;
      } while (bVar12 < 10);
    }
    else {
LAB_0a236e:
      bVar12 = bVar12 + 1;
      uVar14 = uVar14 + 10;
    }
  } while (bVar12 < 10);
LAB_0a237e:
  return CONCAT22(uVar11,param_2);
}


/* ---- disassembly ----
0a224a  mov [-r0],r9
0a224c  mov [-r0],r7
0a224e  mov [-r0],r6
0a2250  mov r14,#0x5354
0a2254  bclr r9.0x0
0a2256  bclr 0xfd06.0xa
0a2258  mov r4,0xc116
0a225c  mov r5,0xc118
0a2260  add r4,0xc11a
0a2264  addc r5,0xc11c
0a2268  sub r4,#0x1
0a226a  subc r5,#0x0
0a226c  mov 0xc110,r4
0a2270  mov 0xc112,r5
0a2274  movb RL6,#0x0
0a2276  LAB_0a2276: mov r4,[r14]
0a2278  mov r5,[r14+#0x2]
0a227c  sub r4,0xc116
0a2280  subc r5,0xc118
0a2284  jmpa cc_UGT,0x0a236e
0a2288  mov r4,[r14+#0x4]
0a228c  mov r5,[r14+#0x6]
0a2290  sub r4,0xc116
0a2294  subc r5,0xc118
0a2298  jmpa cc_C,0x0a236e
0a229c  mov r1,r14
0a229e  add r1,#0x9
0a22a2  movb RL4,[r1]
0a22a4  movbz r4,RL4
0a22a6  mov r5,r12
0a22a8  movbz r5,RL5
0a22aa  and r4,r5
0a22ac  mov r5,r12
0a22ae  movbz r5,RL5
0a22b0  cmp r4,r5
0a22b2  jmpr cc_NE,0x0a235c
0a22b4  mov r4,r12
0a22b6  orb RL4,#0x1
0a22b8  mov r15,r4
0a22ba  movb RL7,[r1]
0a22bc  mov r4,r15
0a22be  andb RL7,RL4
0a22c0  LAB_0a22c0: mov r1,r14
0a22c2  add r1,#0x9
0a22c6  movb RL4,[r1]
0a22c8  movbz r4,RL4
0a22ca  mov r5,r15
0a22cc  movbz r5,RL5
0a22ce  and r4,r5
0a22d0  movbz r5,RL7
0a22d2  cmp r5,r4
0a22d4  jmpr cc_NE,0x0a2358
0a22d6  movb RL4,[r1]
0a22d8  andb RL4,#0x10
0a22dc  cmpb RL4,#0x0
0a22de  jmpr cc_NE,0x0a22e2
0a22e0  bset r9.0x0
0a22e2  LAB_0a22e2: movb RL4,[r14+#0x8]
0a22e6  movbz r4,RL4
0a22e8  movbz r5,0xc05c
0a22ec  and r5,r4
0a22ee  cmp r5,#0x0
0a22f0  jmpr cc_EQ,0x0a2352
0a22f2  mov r4,[r14+#0x4]
0a22f6  mov r5,[r14+#0x6]
0a22fa  sub r4,0xc110
0a22fe  subc r5,0xc112
0a2302  jmpr cc_C,0x0a2344
0a2304  mov r4,r12
0a2306  movbz r4,RL4
0a2308  and r4,#0x8
0a230c  cmp r4,#0x0
0a230e  jmpr cc_EQ,0x0a2340
0a2310  movbz r4,RL7
0a2312  and r4,#0x1
0a2314  cmp r4,#0x0
0a2316  jmpr cc_EQ,0x0a231e
0a2318  bset 0xfd06.0xa
0a231a  movb RL4,#0x0
0a231c  jmpr cc_UC,0x0a237e
0a231e  LAB_0a231e: jnb r9.0x0,0x0a2334
0a2322  movb RL4,0xc04f
0a2326  cmpb RL4,#0x2
0a2328  jmpr cc_NE,0x0a232e
0a232a  movb RL4,#0x0
0a232c  jmpr cc_UC,0x0a237e
0a232e  LAB_0a232e: movb RL4,#0x22
0a2332  jmpr cc_UC,0x0a237e
0a2334  LAB_0a2334: movb RL4,#0x2
0a2336  movb 0xc04f,RL4
0a233a  bset 0xfd06.0x8
0a233c  movb RL4,#0x0
0a233e  jmpr cc_UC,0x0a237e
0a2340  LAB_0a2340: movb RL4,#0x0
0a2342  jmpr cc_UC,0x0a237e
0a2344  LAB_0a2344: movb RL4,[r1]
0a2346  movbz r4,RL4
0a2348  and r4,#0x2
0a234a  cmp r4,#0x0
0a234c  jmpr cc_EQ,0x0a2360
0a234e  mov r4,r13
0a2350  jmpr cc_UC,0x0a237e
0a2352  LAB_0a2352: movb RL4,#0x33
0a2356  jmpr cc_UC,0x0a237e
0a2358  LAB_0a2358: mov r4,r13
0a235a  jmpr cc_UC,0x0a237e
0a235c  LAB_0a235c: mov r4,r13
0a235e  jmpr cc_UC,0x0a237e
0a2360  LAB_0a2360: addb RL6,#0x1
0a2362  add r14,#0xa
0a2366  cmpb RL6,#0xa
0a236a  jmpr cc_C,0x0a22c0
0a236c  jmpr cc_UC,0x0a2374
0a236e  LAB_0a236e: addb RL6,#0x1
0a2370  add r14,#0xa
0a2374  LAB_0a2374: cmpb RL6,#0xa
0a2378  jmpa cc_C,0x0a2276
0a237c  mov r4,r13
0a237e  LAB_0a237e: mov r6,[r0+]
0a2380  mov r7,[r0+]
0a2382  mov r9,[r0+]
0a2384  rets
*/
