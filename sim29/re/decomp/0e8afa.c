// nvm_eeprom_boot_load @ 0e8afa  (828 bytes)

/* WARNING: Removing unreachable block (ram,0x0e8b3e) */
/* Boot Microwire 93C86 EEPROM loader: reads primary + backup (+0x0D word offset) copies of each
   block in prog_nvm_blocks (0x909AE), checks CRC-16 (0dee80), restores valid mirror or calls
   default init cb & queues repair write */

void nvm_eeprom_boot_load(void)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  short sVar4;
  undefined2 uVar5;
  byte bVar6;
  ushort uVar7;
  ushort uVar8;
  bool bVar9;
  ushort local_12;
  short local_10;
  short local_e;
  char local_c;
  
  bVar6 = 0;
  do {
    nvm_eeprom_ewds();
    do {
      uVar8 = v_ssc_job_flags;
    } while ((uVar8 & 0x100) != 0);
    uVar8 = v_ssc_job_flags;
    if ((uVar8 & 1) != 0) {
      bVar6 = bVar6 + 1;
    }
    uVar8 = v_ssc_job_flags;
  } while (((uVar8 & 1) != 0) && (bVar6 < 5));
  nvm_eeprom_sm_event(0);
  uVar8 = 0x49ae;
  local_12 = DAT_0f09ae;
  local_e = 0;
  local_c = '\0';
  uVar7 = DAT_00fdaa;
  DAT_00fdaa = uVar7 & 0xfdff;
  bVar9 = false;
  if (DAT_0f09ae == 0) {
    bVar9 = true;
  }
  while (!bVar9) {
    uVar7 = DAT_00fdaa;
    DAT_00fdaa = uVar7 & 0xf7ff;
    local_10 = local_e + 0xd;
    uVar7 = 0;
    bVar9 = false;
    while ((uVar7 < (*(ushort *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000) >> 1) + 1 && (!bVar9))) {
      bVar6 = 0;
      do {
        nvm_eeprom_read_word(local_10);
        do {
          uVar2 = v_ssc_job_flags;
        } while ((uVar2 & 0x100) != 0);
        uVar2 = v_ssc_job_flags;
        if ((uVar2 & 1) == 0) {
          if (uVar7 == *(ushort *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000) >> 1) {
            uVar5 = DAT_00fb48;
            *(undefined2 *)
             ((uint3)(*(ushort *)((uint3)(uVar8 + 4 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) =
                 uVar5;
          }
          else {
            uVar5 = DAT_00fb48;
            *(undefined2 *)((uint3)(local_12 & 0x3fff) + 0xf0000) = uVar5;
          }
        }
        else {
          bVar6 = bVar6 + 1;
        }
        uVar2 = v_ssc_job_flags;
      } while (((uVar2 & 1) != 0) && (bVar6 < 5));
      if (4 < bVar6) {
        bVar9 = true;
      }
      local_12 = local_12 + 2;
      local_10 = local_10 + 1;
      uVar7 = uVar7 + 1;
    }
    if ((!bVar9) &&
       (uVar7 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000),
       sVar4 = lib_crc16_arc_far(0,uVar7 & 0x3fff,
                                 *(undefined2 *)((uint3)((uVar7 >> 0xe) << 1) + 0xfe00),
                                 *(undefined2 *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000)),
       *(short *)((uint3)(*(ushort *)((uint3)(uVar8 + 4 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) ==
       sVar4)) {
      uVar7 = DAT_00fdaa;
      DAT_00fdaa = uVar7 | 0x800;
    }
    sVar4 = *(short *)((uint3)(*(ushort *)((uint3)(uVar8 + 4 & 0x3fff) + 0xf0000) & 0x3fff) +
                      0xf0000);
    local_12 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000);
    bVar9 = false;
    uVar7 = DAT_00fdaa;
    DAT_00fdaa = uVar7 & 0xfbff;
    local_10 = local_e;
    uVar7 = 0;
    while ((uVar7 < (*(ushort *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000) >> 1) + 1 && (!bVar9))) {
      bVar6 = 0;
      do {
        nvm_eeprom_read_word(local_10);
        do {
          uVar2 = v_ssc_job_flags;
        } while ((uVar2 & 0x100) != 0);
        uVar2 = v_ssc_job_flags;
        if ((uVar2 & 1) == 0) {
          if (uVar7 == *(ushort *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000) >> 1) {
            uVar5 = DAT_00fb48;
            *(undefined2 *)
             ((uint3)(*(ushort *)((uint3)(uVar8 + 4 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) =
                 uVar5;
          }
          else {
            uVar5 = DAT_00fb48;
            *(undefined2 *)((uint3)(local_12 & 0x3fff) + 0xf0000) = uVar5;
          }
        }
        else {
          bVar6 = bVar6 + 1;
        }
        uVar2 = v_ssc_job_flags;
      } while (((uVar2 & 1) != 0) && (bVar6 < 5));
      if (4 < bVar6) {
        bVar9 = true;
      }
      local_12 = local_12 + 2;
      local_10 = local_10 + 1;
      uVar7 = uVar7 + 1;
    }
    if ((!bVar9) &&
       (uVar7 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000),
       sVar3 = lib_crc16_arc_far(0,uVar7 & 0x3fff,
                                 *(undefined2 *)((uint3)((uVar7 >> 0xe) << 1) + 0xfe00),
                                 *(undefined2 *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000)),
       *(short *)((uint3)(*(ushort *)((uint3)(uVar8 + 4 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) ==
       sVar3)) {
      uVar7 = DAT_00fdaa;
      DAT_00fdaa = uVar7 | 0x400;
    }
    uVar7 = DAT_00fdaa;
    if ((uVar7 & 0x400) == 0) {
      uVar7 = DAT_00fdaa;
      if ((uVar7 & 0x800) == 0) {
        sys_call_far_r4r5();
        uVar7 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000);
        uVar5 = lib_crc16_arc_far(0,uVar7 & 0x3fff,
                                  *(undefined2 *)((uint3)((uVar7 >> 0xe) << 1) + 0xfe00),
                                  *(undefined2 *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000));
        *(undefined2 *)
         ((uint3)(*(ushort *)((uint3)(uVar8 + 4 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) = uVar5;
        uVar7 = DAT_00fdaa;
        DAT_00fdaa = uVar7 | 0x200;
        uVar7 = DAT_00fd90;
        DAT_00fd90 = uVar7 | 1;
        nvm_eeprom_queue_write(local_c * '\x02' + '\x01');
      }
      else {
        local_12 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000);
        uVar7 = v_fuel_tc_flags;
        v_fuel_tc_flags = uVar7 | 0x8000;
        bVar9 = false;
        uVar7 = DAT_00fdaa;
        DAT_00fdaa = uVar7 & 0xf7ff;
        local_10 = local_e + 0xd;
        uVar7 = 0;
        while ((uVar7 < (*(ushort *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000) >> 1) + 1 && (!bVar9)))
        {
          bVar6 = 0;
          do {
            nvm_eeprom_read_word(local_10);
            do {
              uVar2 = v_ssc_job_flags;
            } while ((uVar2 & 0x100) != 0);
            uVar2 = v_ssc_job_flags;
            if ((uVar2 & 1) == 0) {
              if (uVar7 == *(ushort *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000) >> 1) {
                uVar5 = DAT_00fb48;
                *(undefined2 *)
                 ((uint3)(*(ushort *)((uint3)(uVar8 + 4 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) =
                     uVar5;
              }
              else {
                uVar5 = DAT_00fb48;
                *(undefined2 *)((uint3)(local_12 & 0x3fff) + 0xf0000) = uVar5;
              }
            }
            else {
              bVar6 = bVar6 + 1;
            }
            uVar2 = v_ssc_job_flags;
          } while (((uVar2 & 1) != 0) && (bVar6 < 5));
          if (4 < bVar6) {
            bVar9 = true;
          }
          local_12 = local_12 + 2;
          local_10 = local_10 + 1;
          uVar7 = uVar7 + 1;
        }
        if ((!bVar9) &&
           (uVar7 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000),
           sVar4 = lib_crc16_arc_far(0,uVar7 & 0x3fff,
                                     *(undefined2 *)((uint3)((uVar7 >> 0xe) << 1) + 0xfe00),
                                     *(undefined2 *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000)),
           *(short *)((uint3)(*(ushort *)((uint3)(uVar8 + 4 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000
                     ) == sVar4)) {
          uVar7 = DAT_00fdaa;
          DAT_00fdaa = uVar7 | 0x800;
        }
      }
    }
    else {
      uVar7 = DAT_00fdaa;
      if (((uVar7 & 0x800) == 0) || (sVar4 != **(short **)((uint3)(uVar8 + 4 & 0x3fff) + 0xf0000)))
      {
        uVar7 = v_fuel_tc_flags;
        v_fuel_tc_flags = uVar7 | 0x8000;
        nvm_eeprom_queue_write(local_c * '\x02' + '\x01');
      }
    }
    local_e = local_e + (*(ushort *)((uint3)(uVar8 + 2 & 0x3fff) + 0xf0000) >> 1) + 1;
    uVar8 = uVar8 + 0xc;
    local_12 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000);
    local_c = local_c + '\x01';
    if ((uVar8 == 0) || (local_12 == 0)) {
      bVar9 = true;
    }
    else {
      bVar9 = false;
    }
  }
  DAT_00d4b0 = 0x49ae;
  DAT_00d4b8 = DAT_0f09ae;
  DAT_00d4ba = 0;
  DAT_00e3bb = 0;
  nvm_eeprom_sm_event(1);
  uVar8 = DAT_00fdf8;
  if ((uVar8 & 0x200) == 0) {
    uVar8 = DAT_00fdaa;
    DAT_00fdaa = uVar8 & 0xfdff;
  }
  else {
    uVar8 = DAT_00fd90;
    if ((uVar8 & 1) != 0) {
      cVar1 = DAT_00c287;
      DAT_00c287 = cVar1 + '\x01';
    }
    uVar8 = v_fuel_tc_flags;
    if ((uVar8 & 0x8000) != 0) {
      sVar4 = DAT_00c372;
      DAT_00c372 = sVar4 + 1;
    }
  }
  uVar8 = DAT_00fdf8;
  DAT_00fdf8 = uVar8 | 0x200;
  return;
}


/* ---- disassembly ----
0e8afa  mov [-r0],r9
0e8afc  mov [-r0],r8
0e8afe  mov [-r0],r7
0e8b00  mov [-r0],r6
0e8b02  sub r0,#0xa
0e8b06  movb RL6,#0x0
0e8b08  LAB_0e8b08: calls 0x0e61ba
0e8b0c  LAB_0e8b0c: jb 0xfdbc.0x8,0x0e8b0c
0e8b10  jnb 0xfdbc.0x0,0x0e8b16
0e8b14  addb RL6,#0x1
0e8b16  LAB_0e8b16: jnb 0xfdbc.0x0,0x0e8b1e
0e8b1a  cmpb RL6,#0x5
0e8b1c  jmpr cc_C,0x0e8b08
0e8b1e  LAB_0e8b1e: mov r12,#0x0
0e8b20  calls 0x0e97ba
0e8b24  mov r8,#0x49ae
0e8b28  mov r4,[r8]
0e8b2a  mov [r0],r4
0e8b2c  mov r5,#0x0
0e8b2e  mov [r0+#0x4],r5
0e8b32  movb RL4,#0x0
0e8b34  movb [r0+#0x6],RL4
0e8b38  bclr 0xfdaa.0x9
0e8b3a  bclr r9.0x0
0e8b3c  cmp r8,#0x0
0e8b3e  jmpr cc_EQ,0x0e8b48
0e8b40  mov r4,[r0]
0e8b42  cmp r4,#0x0
0e8b44  jmpa cc_NE,0x0e8dea
0e8b48  LAB_0e8b48: bset r9.0x0
0e8b4a  jmpa cc_UC,0x0e8dea
0e8b4e  LAB_0e8b4e: bclr 0xfdaa.0xb
0e8b50  mov r4,[r0+#0x4]
0e8b54  add r4,#0xd
0e8b58  mov [r0+#0x2],r4
0e8b5c  mov r7,#0x0
0e8b5e  jmpr cc_UC,0x0e8bb0
0e8b60  LAB_0e8b60: movb RL6,#0x0
0e8b62  LAB_0e8b62: mov r12,[r0+#0x2]
0e8b66  calls 0x0e6110
0e8b6a  LAB_0e8b6a: jb 0xfdbc.0x8,0x0e8b6a
0e8b6e  jnb 0xfdbc.0x0,0x0e8b76
0e8b72  addb RL6,#0x1
0e8b74  jmpr cc_UC,0x0e8b90
0e8b76  LAB_0e8b76: mov r4,[r8+#0x2]
0e8b7a  shr r4,#0x1
0e8b7c  cmp r7,r4
0e8b7e  jmpr cc_NE,0x0e8b8a
0e8b80  mov r4,[r8+#0x4]
0e8b84  mov [r4],0xfb48
0e8b88  jmpr cc_UC,0x0e8b90
0e8b8a  LAB_0e8b8a: mov r4,[r0]
0e8b8c  mov [r4],0xfb48
0e8b90  LAB_0e8b90: jnb 0xfdbc.0x0,0x0e8b98
0e8b94  cmpb RL6,#0x5
0e8b96  jmpr cc_C,0x0e8b62
0e8b98  LAB_0e8b98: cmpb RL6,#0x5
0e8b9a  jmpr cc_C,0x0e8b9e
0e8b9c  bset r9.0x0
0e8b9e  LAB_0e8b9e: mov r4,[r0]
0e8ba0  add r4,#0x2
0e8ba2  mov [r0],r4
0e8ba4  mov r5,[r0+#0x2]
0e8ba8  add r5,#0x1
0e8baa  mov [r0+#0x2],r5
0e8bae  add r7,#0x1
0e8bb0  LAB_0e8bb0: mov r4,r8
0e8bb2  add r4,#0x2
0e8bb4  mov r5,[r4]
0e8bb6  shr r5,#0x1
0e8bb8  add r5,#0x1
0e8bba  cmp r7,r5
0e8bbc  jmpr cc_NC,0x0e8bc2
0e8bbe  jnb r9.0x0,0x0e8b60
0e8bc2  LAB_0e8bc2: jb r9.0x0,0x0e8bee
0e8bc6  mov r12,#0x0
0e8bc8  mov r4,[r8]
0e8bca  mov r13,r4
0e8bcc  mov r14,r13
0e8bce  shr r14,#0xe
0e8bd0  shl r14,#0x1
0e8bd2  mov r14,[r14+#0xfe00]
0e8bd6  and r13,#0x3fff
0e8bda  mov r15,[r8+#0x2]
0e8bde  calls 0x0dee80
0e8be2  mov r5,[r8+#0x4]
0e8be6  mov r2,[r5]
0e8be8  cmp r2,r4
0e8bea  jmpr cc_NE,0x0e8bee
0e8bec  bset 0xfdaa.0xb
0e8bee  LAB_0e8bee: mov r4,r8
0e8bf0  add r4,#0x4
0e8bf2  mov r5,[r4]
0e8bf4  mov r4,[r5]
0e8bf6  mov [r0+#0x8],r4
0e8bfa  mov r5,[r8]
0e8bfc  mov [r0],r5
0e8bfe  bclr r9.0x0
0e8c00  bclr 0xfdaa.0xa
0e8c02  mov r2,[r0+#0x4]
0e8c06  mov [r0+#0x2],r2
0e8c0a  mov r7,#0x0
0e8c0c  jmpr cc_UC,0x0e8c5e
0e8c0e  LAB_0e8c0e: movb RL6,#0x0
0e8c10  LAB_0e8c10: mov r12,[r0+#0x2]
0e8c14  calls 0x0e6110
0e8c18  LAB_0e8c18: jb 0xfdbc.0x8,0x0e8c18
0e8c1c  jnb 0xfdbc.0x0,0x0e8c24
0e8c20  addb RL6,#0x1
0e8c22  jmpr cc_UC,0x0e8c3e
0e8c24  LAB_0e8c24: mov r4,[r8+#0x2]
0e8c28  shr r4,#0x1
0e8c2a  cmp r7,r4
0e8c2c  jmpr cc_NE,0x0e8c38
0e8c2e  mov r4,[r8+#0x4]
0e8c32  mov [r4],0xfb48
0e8c36  jmpr cc_UC,0x0e8c3e
0e8c38  LAB_0e8c38: mov r4,[r0]
0e8c3a  mov [r4],0xfb48
0e8c3e  LAB_0e8c3e: jnb 0xfdbc.0x0,0x0e8c46
0e8c42  cmpb RL6,#0x5
0e8c44  jmpr cc_C,0x0e8c10
0e8c46  LAB_0e8c46: cmpb RL6,#0x5
0e8c48  jmpr cc_C,0x0e8c4c
0e8c4a  bset r9.0x0
0e8c4c  LAB_0e8c4c: mov r4,[r0]
0e8c4e  add r4,#0x2
0e8c50  mov [r0],r4
0e8c52  mov r5,[r0+#0x2]
0e8c56  add r5,#0x1
0e8c58  mov [r0+#0x2],r5
0e8c5c  add r7,#0x1
0e8c5e  LAB_0e8c5e: mov r4,[r8+#0x2]
0e8c62  shr r4,#0x1
0e8c64  add r4,#0x1
0e8c66  cmp r7,r4
0e8c68  jmpr cc_NC,0x0e8c6e
0e8c6a  jnb r9.0x0,0x0e8c0e
0e8c6e  LAB_0e8c6e: jb r9.0x0,0x0e8c9a
0e8c72  mov r12,#0x0
0e8c74  mov r4,[r8]
0e8c76  mov r13,r4
0e8c78  mov r14,r13
0e8c7a  shr r14,#0xe
0e8c7c  shl r14,#0x1
0e8c7e  mov r14,[r14+#0xfe00]
0e8c82  and r13,#0x3fff
0e8c86  mov r15,[r8+#0x2]
0e8c8a  calls 0x0dee80
0e8c8e  mov r5,[r8+#0x4]
0e8c92  mov r2,[r5]
0e8c94  cmp r2,r4
0e8c96  jmpr cc_NE,0x0e8c9a
0e8c98  bset 0xfdaa.0xa
0e8c9a  LAB_0e8c9a: jnb 0xfdaa.0xa,0x0e8cc6
0e8c9e  jnb 0xfdaa.0xb,0x0e8cb0
0e8ca2  mov r2,[r8+#0x4]
0e8ca6  mov r4,[r0+#0x8]
0e8caa  cmp r4,[r2]
0e8cac  jmpa cc_EQ,0x0e8db6
0e8cb0  LAB_0e8cb0: bset 0xfd8e.0xf
0e8cb2  movb RL4,[r0+#0x6]
0e8cb6  movbz r4,RL4
0e8cb8  shl r4,#0x1
0e8cba  addb RL4,#0x1
0e8cbc  movbz r12,RL4
0e8cbe  calls 0x0e8e36
0e8cc2  jmpa cc_UC,0x0e8db6
0e8cc6  LAB_0e8cc6: jnb 0xfdaa.0xb,0x0e8d72
0e8cca  mov r4,[r8]
0e8ccc  mov [r0],r4
0e8cce  bset 0xfd8e.0xf
0e8cd0  bclr r9.0x0
0e8cd2  bclr 0xfdaa.0xb
0e8cd4  mov r5,[r0+#0x4]
0e8cd8  add r5,#0xd
0e8cdc  mov [r0+#0x2],r5
0e8ce0  mov r7,#0x0
0e8ce2  jmpr cc_UC,0x0e8d34
0e8ce4  LAB_0e8ce4: movb RL6,#0x0
0e8ce6  LAB_0e8ce6: mov r12,[r0+#0x2]
0e8cea  calls 0x0e6110
0e8cee  LAB_0e8cee: jb 0xfdbc.0x8,0x0e8cee
0e8cf2  jnb 0xfdbc.0x0,0x0e8cfa
0e8cf6  addb RL6,#0x1
0e8cf8  jmpr cc_UC,0x0e8d14
0e8cfa  LAB_0e8cfa: mov r4,[r8+#0x2]
0e8cfe  shr r4,#0x1
0e8d00  cmp r7,r4
0e8d02  jmpr cc_NE,0x0e8d0e
0e8d04  mov r4,[r8+#0x4]
0e8d08  mov [r4],0xfb48
0e8d0c  jmpr cc_UC,0x0e8d14
0e8d0e  LAB_0e8d0e: mov r4,[r0]
0e8d10  mov [r4],0xfb48
0e8d14  LAB_0e8d14: jnb 0xfdbc.0x0,0x0e8d1c
0e8d18  cmpb RL6,#0x5
0e8d1a  jmpr cc_C,0x0e8ce6
0e8d1c  LAB_0e8d1c: cmpb RL6,#0x5
0e8d1e  jmpr cc_C,0x0e8d22
0e8d20  bset r9.0x0
0e8d22  LAB_0e8d22: mov r4,[r0]
0e8d24  add r4,#0x2
0e8d26  mov [r0],r4
0e8d28  mov r5,[r0+#0x2]
0e8d2c  add r5,#0x1
0e8d2e  mov [r0+#0x2],r5
0e8d32  add r7,#0x1
0e8d34  LAB_0e8d34: mov r4,[r8+#0x2]
0e8d38  shr r4,#0x1
0e8d3a  add r4,#0x1
0e8d3c  cmp r7,r4
0e8d3e  jmpr cc_NC,0x0e8d44
0e8d40  jnb r9.0x0,0x0e8ce4
0e8d44  LAB_0e8d44: jb r9.0x0,0x0e8db6
0e8d48  mov r12,#0x0
0e8d4a  mov r4,[r8]
0e8d4c  mov r13,r4
0e8d4e  mov r14,r13
0e8d50  shr r14,#0xe
0e8d52  shl r14,#0x1
0e8d54  mov r14,[r14+#0xfe00]
0e8d58  and r13,#0x3fff
0e8d5c  mov r15,[r8+#0x2]
0e8d60  calls 0x0dee80
0e8d64  mov r5,[r8+#0x4]
0e8d68  mov r2,[r5]
0e8d6a  cmp r2,r4
0e8d6c  jmpr cc_NE,0x0e8db6
0e8d6e  bset 0xfdaa.0xb
0e8d70  jmpr cc_UC,0x0e8db6
0e8d72  LAB_0e8d72: mov r4,r8
0e8d74  add r4,#0x6
0e8d76  mov r10,r4
0e8d78  mov r4,[r10+]
0e8d7a  mov r5,[r10]
0e8d7c  calls 0x0df536
0e8d80  mov r12,#0x0
0e8d82  mov r4,[r8]
0e8d84  mov r13,r4
0e8d86  mov r14,r13
0e8d88  shr r14,#0xe
0e8d8a  shl r14,#0x1
0e8d8c  mov r14,[r14+#0xfe00]
0e8d90  and r13,#0x3fff
0e8d94  mov r15,[r8+#0x2]
0e8d98  calls 0x0dee80
0e8d9c  mov r5,[r8+#0x4]
0e8da0  mov [r5],r4
0e8da2  bset 0xfdaa.0x9
0e8da4  bset 0xfd90.0x0
0e8da6  movb RL4,[r0+#0x6]
0e8daa  movbz r4,RL4
0e8dac  shl r4,#0x1
0e8dae  addb RL4,#0x1
0e8db0  movbz r12,RL4
0e8db2  calls 0x0e8e36
0e8db6  LAB_0e8db6: mov r4,[r8+#0x2]
0e8dba  shr r4,#0x1
0e8dbc  mov r5,[r0+#0x4]
0e8dc0  add r5,r4
0e8dc2  add r5,#0x1
0e8dc4  mov [r0+#0x4],r5
0e8dc8  add r8,#0xc
0e8dcc  mov r4,[r8]
0e8dce  mov [r0],r4
0e8dd0  movb RL4,[r0+#0x6]
0e8dd4  addb RL4,#0x1
0e8dd6  movb [r0+#0x6],RL4
0e8dda  cmp r8,#0x0
0e8ddc  jmpr cc_EQ,0x0e8de4
0e8dde  mov r4,[r0]
0e8de0  cmp r4,#0x0
0e8de2  jmpr cc_NE,0x0e8de8
0e8de4  LAB_0e8de4: bset r9.0x0
0e8de6  jmpr cc_UC,0x0e8dea
0e8de8  LAB_0e8de8: bclr r9.0x0
0e8dea  LAB_0e8dea: jb r9.0x0,0x0e8df2
0e8dee  jmpa cc_UC,0x0e8b4e
0e8df2  LAB_0e8df2: mov r4,#0x49ae
0e8df6  mov 0xd4b0,r4
0e8dfa  mov r5,[r4]
0e8dfc  mov 0xd4b8,r5
0e8e00  mov 0xd4ba,0xff1c
0e8e04  movb 0xe3bb,0xff1c
0e8e08  mov r12,#0x1
0e8e0a  calls 0x0e97ba
0e8e0e  jnb 0xfdf8.0x9,0x0e8e24
0e8e12  jnb 0xfd90.0x0,0x0e8e1a
0e8e16  subb 0xc287,0xff1e
0e8e1a  LAB_0e8e1a: jnb 0xfd8e.0xf,0x0e8e26
0e8e1e  sub 0xc372,0xff1e
0e8e22  jmpr cc_UC,0x0e8e26
0e8e24  LAB_0e8e24: bclr 0xfdaa.0x9
0e8e26  LAB_0e8e26: bset 0xfdf8.0x9
0e8e28  add r0,#0xa
0e8e2c  mov r6,[r0+]
0e8e2e  mov r7,[r0+]
0e8e30  mov r8,[r0+]
0e8e32  mov r9,[r0+]
0e8e34  rets
*/
