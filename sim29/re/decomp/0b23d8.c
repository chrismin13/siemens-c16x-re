// diag_pid_scale @ 0b23d8  (542 bytes)

/* WARNING: Removing unreachable block (ram,0x0b25c6) */
/* WARNING: Removing unreachable block (ram,0x0b259a) */
/* WARNING: Removing unreachable block (ram,0x0b24ea) */
/* WARNING: Removing unreachable block (ram,0x0b2540) */
/* WARNING: Removing unreachable block (ram,0x0b2518) */
/* Generic OBD/diagnostic PID linear scaler using 10-byte descriptor table 0x92AAA (u8/s8/u16/s16
   sign, mul, div, offset) */

void diag_pid_scale(ushort unaff_00000000,ushort unaff_00000002,byte unaff_00000004)

{
  bool bVar1;
  ushort uVar2;
  int iVar3;
  byte bVar4;
  undefined1 uVar5;
  ushort uVar6;
  undefined2 uVar7;
  ushort local_a;
  
  bVar4 = *(byte *)((uint3)((ushort)unaff_00000004 * 10) + 0x92aaa);
  if ((bVar4 != 2) && (bVar4 != 3)) {
    if (bVar4 == 1) {
      unaff_00000000 = (ushort)(char)unaff_00000000;
    }
    else if (bVar4 == 0) {
      unaff_00000000 = unaff_00000000 & 0xff;
    }
    else {
      unaff_00000000 = 0;
      unaff_00000004 = 0;
    }
  }
  if (((bVar4 & 1) == 0) || (-1 < (short)unaff_00000000)) {
    bVar4 = 0;
  }
  else {
    bVar4 = 1;
  }
  if (bVar4 != 0) {
    unaff_00000000 = -unaff_00000000;
  }
  uVar2 = (ushort)unaff_00000004 * 10;
  local_a = *(ushort *)((uint3)uVar2 + 0x92aac);
  if ((short)local_a < 0) {
    bVar4 = ~bVar4;
    local_a = -local_a;
  }
  iVar3 = (uint)unaff_00000000 * (uint)local_a;
  if (bVar4 != 0) {
    iVar3 = CONCAT22(-((short)((uint)iVar3 >> 0x10) + (ushort)((short)iVar3 != 0)),-(short)iVar3);
  }
  iVar3 = iVar3 + CONCAT22(*(undefined2 *)((uint3)uVar2 + 0x92ab0),
                           *(undefined2 *)((uint3)uVar2 + 0x92aae));
  uVar6 = (ushort)*(byte *)((uint3)uVar2 + 0x92ab2);
  while( true ) {
    uVar7 = (undefined2)iVar3;
    bVar1 = uVar6 == 0;
    uVar6 = uVar6 - 1;
    if (bVar1) break;
    iVar3 = iVar3 >> 1;
  }
  uVar5 = (undefined1)iVar3;
  if ((iVar3 < 0) || (iVar3 == 0)) {
    if (*(char *)((uint3)(uVar2 + 0x6ab3 & 0x3fff) + 0xf0000) == '\x01') {
      if (iVar3 < -0x80) {
        *(undefined1 *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) = 0x80;
      }
      else {
        *(undefined1 *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) = uVar5;
      }
    }
    else if (*(char *)((uint3)(uVar2 + 0x6ab3 & 0x3fff) + 0xf0000) == '\x03') {
      if (iVar3 < -0x8000) {
        *(undefined2 *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) = 0x8000;
      }
      else {
        *(undefined2 *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) = uVar7;
      }
    }
    else {
      *(undefined2 *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) = 0;
    }
  }
  else {
    uVar2 = uVar2 + 0x6ab3;
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 1) == 0) {
      if (*(char *)((uint3)(uVar2 & 0x3fff) + 0xf0000) == '\0') {
        if (iVar3 < 0x100) {
          *(undefined1 *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) = uVar5;
        }
        else {
          *(undefined1 *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) = 0xff;
        }
      }
      else if (((*(char *)((uint3)(uVar2 & 0x3fff) + 0xf0000) == '\x02') && (-1 < iVar3)) &&
              ((short)((uint)iVar3 >> 0x10) != 0)) {
        *(undefined2 *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) = 0xffff;
      }
      else {
        *(undefined2 *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) = uVar7;
      }
    }
    else if (*(char *)((uint3)(uVar2 & 0x3fff) + 0xf0000) == '\x01') {
      if (iVar3 < 0x80) {
        *(undefined1 *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) = uVar5;
      }
      else {
        *(undefined1 *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) = 0x7f;
      }
    }
    else if ((*(char *)((uint3)(uVar2 & 0x3fff) + 0xf0000) == '\x03') && (0x7fff < iVar3)) {
      *(undefined2 *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) = 0x7fff;
    }
    else {
      *(undefined2 *)((uint3)(unaff_00000002 & 0x3fff) + 0xf0000) = uVar7;
    }
  }
  return;
}


/* ---- disassembly ----
0b23d8  mov [-r0],r9
0b23da  mov [-r0],r8
0b23dc  mov [-r0],r7
0b23de  mov [-r0],r6
0b23e0  sub r0,#0x2
0b23e2  movb RL6,[r0+#0xe]
0b23e6  movbz r4,RL6
0b23e8  mov r5,r4
0b23ea  shl r5,#0x2
0b23ec  add r5,r4
0b23ee  shl r5,#0x1
0b23f0  movb RL7,[r5+#0x6aaa]
0b23f4  cmpb RL7,#0x2
0b23f6  jmpr cc_NE,0x0b2400
0b23f8  mov r8,[r0+#0xa]
0b23fc  mov r9,#0x0
0b23fe  jmpr cc_UC,0x0b2436
0b2400  LAB_0b2400: movbz r4,RL7
0b2402  cmp r4,#0x3
0b2404  jmpr cc_NE,0x0b2410
0b2406  mov r8,[r0+#0xa]
0b240a  mov r9,r8
0b240c  ashr r9,#0xf
0b240e  jmpr cc_UC,0x0b2436
0b2410  LAB_0b2410: movbz r4,RL7
0b2412  cmp r4,#0x1
0b2414  jmpr cc_NE,0x0b2422
0b2416  movb RL4,[r0+#0xa]
0b241a  movbs r8,RL4
0b241c  mov r9,r8
0b241e  ashr r9,#0xf
0b2420  jmpr cc_UC,0x0b2436
0b2422  LAB_0b2422: cmpb RL7,#0x0
0b2424  jmpr cc_NE,0x0b2430
0b2426  movb RL4,[r0+#0xa]
0b242a  movbz r8,RL4
0b242c  mov r9,#0x0
0b242e  jmpr cc_UC,0x0b2436
0b2430  LAB_0b2430: mov r8,#0x0
0b2432  mov r9,#0x0
0b2434  movb RL6,#0x0
0b2436  LAB_0b2436: movb RL4,#0x1
0b2438  andb RL4,RL7
0b243a  cmpb RL4,#0x0
0b243c  jmpr cc_EQ,0x0b244c
0b243e  jmpr cc_UC,0x0b2440
0b2440  LAB_0b2440: mov r4,r8
0b2442  cmp r4,#0x0
0b2444  jmpr cc_SGE,0x0b244c
0b2446  jmpr cc_UC,0x0b2448
0b2448  LAB_0b2448: movb RL4,#0x1
0b244a  jmpr cc_UC,0x0b244e
0b244c  LAB_0b244c: movb RL4,#0x0
0b244e  LAB_0b244e: movb RL7,RL4
0b2450  cmpb RL7,#0x0
0b2452  jmpr cc_EQ,0x0b245e
0b2454  mov r4,r8
0b2456  neg r4
0b2458  mov r5,#0x0
0b245a  mov r8,r4
0b245c  mov r9,r5
0b245e  LAB_0b245e: movbz r4,RL6
0b2460  mov r13,r4
0b2462  shl r13,#0x2
0b2464  add r13,r4
0b2466  shl r13,#0x1
0b2468  mov r4,[r13+#0x6aac]
0b246c  mov [r0],r4
0b246e  cmp r4,#0x0
0b2470  jmpr cc_SGE,0x0b247e
0b2472  movb RL4,RL7
0b2474  cplb RL4
0b2476  movb RL7,RL4
0b2478  mov r4,[r0]
0b247a  neg r4
0b247c  mov [r0],r4
0b247e  LAB_0b247e: mov r4,r8
0b2480  mov r2,[r0]
0b2482  mulu r4,r2
0b2484  mov r5,0xfe0c
0b2488  mov r4,0xfe0e
0b248c  mov r8,r4
0b248e  mov r9,r5
0b2490  cmpb RL7,#0x0
0b2492  jmpr cc_EQ,0x0b24a2
0b2494  mov r4,r8
0b2496  mov r5,r9
0b2498  neg r4
0b249a  addc r5,#0x0
0b249c  neg r5
0b249e  mov r8,r4
0b24a0  mov r9,r5
0b24a2  LAB_0b24a2: mov r4,[r13+#0x6aae]
0b24a6  mov r5,[r13+#0x6ab0]
0b24aa  add r8,r4
0b24ac  addc r9,r5
0b24ae  movb RL4,[r13+#0x6ab2]
0b24b2  movbz r4,RL4
0b24b4  jmpr cc_UC,0x0b24be
0b24b6  LAB_0b24b6: shr r8,#0x1
0b24b8  bmov r8.0xf,r9.0x0
0b24bc  ashr r9,#0x1
0b24be  LAB_0b24be: cmpd1 r4,#0x0
0b24c0  jmpr cc_NE,0x0b24b6
0b24c2  cmp r9,#0x0
0b24c4  jmpr cc_SLT,0x0b2584
0b24c6  jmpr cc_SGT,0x0b24cc
0b24c8  cmp r8,#0x0
0b24ca  jmpr cc_ULE,0x0b2584
0b24cc  LAB_0b24cc: mov r12,#0x6ab3
0b24d0  add r12,r13
0b24d2  movb RL4,[r12]
0b24d4  movbz r4,RL4
0b24d6  and r4,#0x1
0b24d8  cmp r4,#0x0
0b24da  jmpr cc_EQ,0x0b2534
0b24dc  movb RL4,[r12]
0b24de  movbz r4,RL4
0b24e0  cmp r4,#0x1
0b24e2  jmpr cc_NE,0x0b250a
0b24e4  cmp r9,#0x0
0b24e6  jmpr cc_SLT,0x0b24fe
0b24e8  jmpr cc_SGT,0x0b24f0
0b24ea  cmp r8,#0x7f
0b24ee  jmpr cc_ULE,0x0b24fe
0b24f0  LAB_0b24f0: movb RL4,#0x7f
0b24f4  mov r5,[r0+#0xc]
0b24f8  movb [r5],RL4
0b24fa  jmpa cc_UC,0x0b25ea
0b24fe  LAB_0b24fe: mov r4,r8
0b2500  mov r5,[r0+#0xc]
0b2504  movb [r5],RL4
0b2506  jmpa cc_UC,0x0b25ea
0b250a  LAB_0b250a: movb RL4,[r12]
0b250c  movbz r4,RL4
0b250e  cmp r4,#0x3
0b2510  jmpr cc_NE,0x0b252a
0b2512  cmp r9,#0x0
0b2514  jmpr cc_SLT,0x0b252a
0b2516  jmpr cc_SGT,0x0b251e
0b2518  cmp r8,#0x7fff
0b251c  jmpr cc_ULE,0x0b252a
0b251e  LAB_0b251e: mov r4,#0x7fff
0b2522  mov r5,[r0+#0xc]
0b2526  mov [r5],r4
0b2528  jmpr cc_UC,0x0b25ea
0b252a  LAB_0b252a: mov r4,r8
0b252c  mov r5,[r0+#0xc]
0b2530  mov [r5],r4
0b2532  jmpr cc_UC,0x0b25ea
0b2534  LAB_0b2534: movb RL4,[r12]
0b2536  cmpb RL4,#0x0
0b2538  jmpr cc_NE,0x0b255c
0b253a  cmp r9,#0x0
0b253c  jmpr cc_SLT,0x0b2552
0b253e  jmpr cc_SGT,0x0b2546
0b2540  cmp r8,#0xff
0b2544  jmpr cc_ULE,0x0b2552
0b2546  LAB_0b2546: movb RL4,#0xff
0b254a  mov r5,[r0+#0xc]
0b254e  movb [r5],RL4
0b2550  jmpr cc_UC,0x0b25ea
0b2552  LAB_0b2552: mov r4,r8
0b2554  mov r5,[r0+#0xc]
0b2558  movb [r5],RL4
0b255a  jmpr cc_UC,0x0b25ea
0b255c  LAB_0b255c: movb RL4,[r12]
0b255e  cmpb RL4,#0x2
0b2560  jmpr cc_NE,0x0b257a
0b2562  cmp r9,#0x0
0b2564  jmpr cc_SLT,0x0b257a
0b2566  jmpr cc_SGT,0x0b256e
0b2568  cmp r8,#0xffff
0b256c  jmpr cc_ULE,0x0b257a
0b256e  LAB_0b256e: mov r4,#0xffff
0b2572  mov r5,[r0+#0xc]
0b2576  mov [r5],r4
0b2578  jmpr cc_UC,0x0b25ea
0b257a  LAB_0b257a: mov r4,r8
0b257c  mov r5,[r0+#0xc]
0b2580  mov [r5],r4
0b2582  jmpr cc_UC,0x0b25ea
0b2584  LAB_0b2584: mov r12,#0x6ab3
0b2588  add r12,r13
0b258a  movb RL4,[r12]
0b258c  movbz r4,RL4
0b258e  cmp r4,#0x1
0b2590  jmpr cc_NE,0x0b25b6
0b2592  cmp r9,#0xffff
0b2596  jmpr cc_SGT,0x0b25ac
0b2598  jmpr cc_SLT,0x0b25a0
0b259a  cmp r8,#0xff80
0b259e  jmpr cc_NC,0x0b25ac
0b25a0  LAB_0b25a0: movb RL4,#0x80
0b25a4  mov r5,[r0+#0xc]
0b25a8  movb [r5],RL4
0b25aa  jmpr cc_UC,0x0b25ea
0b25ac  LAB_0b25ac: mov r4,r8
0b25ae  mov r5,[r0+#0xc]
0b25b2  movb [r5],RL4
0b25b4  jmpr cc_UC,0x0b25ea
0b25b6  LAB_0b25b6: movb RL4,[r12]
0b25b8  movbz r4,RL4
0b25ba  cmp r4,#0x3
0b25bc  jmpr cc_NE,0x0b25e2
0b25be  cmp r9,#0xffff
0b25c2  jmpr cc_SGT,0x0b25d8
0b25c4  jmpr cc_SLT,0x0b25cc
0b25c6  cmp r8,#0x8000
0b25ca  jmpr cc_NC,0x0b25d8
0b25cc  LAB_0b25cc: mov r4,#0x8000
0b25d0  mov r5,[r0+#0xc]
0b25d4  mov [r5],r4
0b25d6  jmpr cc_UC,0x0b25ea
0b25d8  LAB_0b25d8: mov r4,r8
0b25da  mov r5,[r0+#0xc]
0b25de  mov [r5],r4
0b25e0  jmpr cc_UC,0x0b25ea
0b25e2  LAB_0b25e2: mov r4,#0x0
0b25e4  mov r5,[r0+#0xc]
0b25e8  mov [r5],r4
0b25ea  LAB_0b25ea: add r0,#0x2
0b25ec  mov r6,[r0+]
0b25ee  mov r7,[r0+]
0b25f0  mov r8,[r0+]
0b25f2  mov r9,[r0+]
0b25f4  rets
*/
