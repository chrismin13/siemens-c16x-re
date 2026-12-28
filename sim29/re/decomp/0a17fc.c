// FUN_0a17fc @ 0a17fc  (696 bytes)

void FUN_0a17fc(void)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  int iVar5;
  short sVar6;
  ushort uVar7;
  uint uVar8;
  
  sVar6 = DAT_00fd06;
  if (sVar6 < 0) {
    DAT_00c061 = 0x22;
  }
  else {
    sVar6 = DAT_00c0f6;
    if ((*(byte *)(uint3)(sVar6 + 1) & 1) == 0) {
      bVar1 = DAT_00e077;
      sVar6 = DAT_00c0fc;
      if (bVar1 + 2 == sVar6) {
        bVar3 = DAT_00e075;
        bVar1 = DAT_00c05c;
        if (((ushort)bVar1 & 2 << (ushort)bVar3) == 0) {
          cVar2 = DAT_00e074;
          if (cVar2 == -1) {
            DAT_00c061 = 0x22;
          }
          else {
            cVar2 = DAT_00e074;
            DAT_00e074 = cVar2 + '\x01';
            sVar6 = DAT_00c0f6;
            cVar2 = DAT_00e074;
            if (*(char *)(uint3)(sVar6 + 1) == cVar2) {
              DAT_00c061 = 0;
              cVar2 = DAT_00e074;
              if (cVar2 == -2) {
                uVar8 = ZEXT34(&DAT_003f5c);
              }
              else {
                uVar4 = DAT_00e075;
                uVar8 = FUN_0df5d4();
              }
              for (uVar7 = 0; bVar1 = DAT_00e077, uVar7 < bVar1; uVar7 = uVar7 + 1) {
                bVar1 = DAT_00e076;
                iVar5 = uVar8 + CONCAT12(CARRY2(uVar7,(ushort)bVar1),uVar7 + bVar1);
                sVar6 = DAT_00c0f6;
                if (*(char *)((uint3)(ushort)iVar5 + (uint3)(ushort)((uint)iVar5 >> 0x10) * 0x10000)
                    != *(char *)(sVar6 + 2 + uVar7)) {
                  uVar7 = DAT_00fd06;
                  DAT_00fd06 = uVar7 | 0x8000;
                  DAT_00f830 = 10;
                  cVar2 = DAT_00d52e;
                  if (cVar2 != -0x5b) {
                    DAT_00c122 = 0xa5;
                    FUN_09aad2((short)&DAT_00d52e,(short)&DAT_00c122,1);
                  }
                  DAT_00c061 = 0x35;
                  break;
                }
              }
              cVar2 = DAT_00c061;
              if (cVar2 == '\0') {
                DAT_00c05c = 0;
                bVar3 = DAT_00e075;
                bVar1 = DAT_00c05c;
                DAT_00c05c = bVar1 | (byte)(2 << (ushort)bVar3);
                DAT_00c10e = 2;
                sVar6 = DAT_00c0f6;
                DAT_00c171 = *(undefined1 *)(uint3)(sVar6 + 1);
                DAT_00c170 = 0x67;
                uVar7 = DAT_00fd06;
                DAT_00fd06 = uVar7 | 0x20;
              }
            }
            else {
              DAT_00c061 = 0x22;
            }
            DAT_00e074 = 0xff;
          }
        }
        else {
          DAT_00c10e = 2;
          sVar6 = DAT_00c0f6;
          DAT_00c171 = *(undefined1 *)(uint3)(sVar6 + 1);
          DAT_00c170 = 0x67;
          DAT_00c061 = 0;
          uVar7 = DAT_00fd06;
          DAT_00fd06 = uVar7 | 0x20;
        }
      }
      else {
        DAT_00c061 = 0x12;
      }
    }
    else {
      sVar6 = DAT_00c0fc;
      if (sVar6 == 2) {
        DAT_00e076 = 0;
        DAT_00e074 = 0xff;
        DAT_00c061 = 0x31;
        DAT_00e075 = 0;
        do {
          bVar1 = DAT_00e075;
          sVar6 = DAT_00c0f6;
          if (*(char *)(uint3)(bVar1 + 0x5312) == *(char *)(sVar6 + 1)) {
            DAT_00e074 = *(undefined1 *)ZEXT23((char *)(sVar6 + 1));
            bVar3 = DAT_00e075;
            bVar1 = DAT_00c05c;
            if (((ushort)bVar1 & 2 << (ushort)bVar3) == 0) {
              bVar1 = DAT_00e075;
              DAT_00e076 = *(byte *)(uint3)(bVar1 + 0x5315);
              bVar3 = DAT_00e075;
              DAT_00e077 = *(undefined1 *)(uint3)(bVar3 + 0x5318);
              DAT_00c10e = (ushort)*(byte *)(uint3)(bVar1 + 0x5315);
              cVar2 = DAT_00e074;
              if (cVar2 == -3) {
                uVar8 = ZEXT34(&DAT_003f5c);
              }
              else {
                FUN_0a24a6();
                uVar4 = DAT_00e075;
                uVar8 = FUN_0df5d4();
              }
              uVar7 = 0;
              while( true ) {
                bVar1 = DAT_00e076;
                if (bVar1 <= uVar7) break;
                *(undefined1 *)(uint3)((short)&DAT_00c172 + uVar7) =
                     *(undefined1 *)
                      ((uint3)(ushort)(uVar8 + uVar7) +
                      (uint3)(ushort)(uVar8 + uVar7 >> 0x10) * 0x10000);
                uVar7 = uVar7 + 1;
              }
              sVar6 = DAT_00c10e;
              DAT_00c10e = sVar6 + 2;
            }
            else {
              DAT_00c05c = 0;
              bVar3 = DAT_00e075;
              bVar1 = DAT_00c05c;
              DAT_00c05c = bVar1 | (byte)(2 << (ushort)bVar3);
              bVar1 = DAT_00e075;
              DAT_00e076 = *(byte *)(uint3)(bVar1 + 0x5315);
              DAT_00c10e = *(byte *)(uint3)(bVar1 + 0x5315) + 2;
              for (sVar6 = 1; bVar1 = DAT_00e076, sVar6 < (short)(bVar1 + 1); sVar6 = sVar6 + 1) {
                *(undefined1 *)(uint3)(ushort)((short)&DAT_00c171 + sVar6) = 0;
              }
            }
            DAT_00c061 = 0;
            DAT_00c170 = 0x67;
            sVar6 = DAT_00c0f6;
            DAT_00c171 = *(undefined1 *)(uint3)(sVar6 + 1);
            uVar7 = DAT_00fd06;
            DAT_00fd06 = uVar7 | 0x20;
            return;
          }
          cVar2 = DAT_00e075;
          DAT_00e075 = cVar2 + '\x01';
          bVar1 = DAT_00e075;
        } while (bVar1 < 3);
      }
      else {
        DAT_00e074 = 0xff;
        DAT_00c061 = 0x12;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0a17fc  mov [-r0],r9
0a17fe  mov [-r0],r8
0a1800  mov [-r0],r7
0a1802  mov [-r0],r6
0a1804  movb RL4,#0x0
0a1806  bmov r4.0x0,0xfd06.0xf
0a180a  cmpb RL4,#0x1
0a180c  jmpr cc_NE,0x0a181a
0a180e  movb RL4,#0x22
0a1812  movb 0xc061,RL4
0a1816  jmpa cc_UC,0x0a1aaa
0a181a  LAB_0a181a: mov r4,0xc0f6
0a181e  movb RL5,[r4+#0x1]
0a1822  movbz r5,RL5
0a1824  and r5,#0x1
0a1826  cmp r5,#0x0
0a1828  jmpa cc_EQ,0x0a1960
0a182c  mov r5,0xc0fc
0a1830  cmp r5,#0x2
0a1832  jmpa cc_NE,0x0a1950
0a1836  movb 0xe076,0xff1c
0a183a  movb 0xe074,0xff1e
0a183e  movb RL4,#0x31
0a1842  movb 0xc061,RL4
0a1846  movb 0xe075,0xff1c
0a184a  LAB_0a184a: movbz r4,0xe075
0a184e  movb RL5,[r4+#0x5312]
0a1852  mov r1,0xc0f6
0a1856  add r1,#0x1
0a1858  cmpb RL5,[r1]
0a185a  jmpr cc_NE,0x0a193e
0a185c  movb 0xe074,[r1]
0a1860  movbz r4,0xe075
0a1864  mov r5,#0x2
0a1866  shl r5,r4
0a1868  movbz r4,0xc05c
0a186c  and r4,r5
0a186e  cmp r4,#0x0
0a1870  jmpr cc_EQ,0x0a18ae
0a1872  movb 0xc05c,0xff1c
0a1876  movbz r4,0xe075
0a187a  mov r5,#0x2
0a187c  shl r5,r4
0a187e  orb 0xc05c,RL5
0a1882  movbz r4,0xe075
0a1886  movb RL5,[r4+#0x5315]
0a188a  movb 0xe076,RL5
0a188e  movbz r4,RL5
0a1890  add r4,#0x2
0a1892  mov 0xc10e,r4
0a1896  mov r6,#0x1
0a1898  jmpr cc_UC,0x0a18a2
0a189a  LAB_0a189a: movb RL4,#0x0
0a189c  movb [r6+#0xc171],RL4
0a18a0  add r6,#0x1
0a18a2  LAB_0a18a2: movbz r4,0xe076
0a18a6  add r4,#0x1
0a18a8  cmp r6,r4
0a18aa  jmpr cc_SLT,0x0a189a
0a18ac  jmpr cc_UC,0x0a1920
0a18ae  LAB_0a18ae: movbz r4,0xe075
0a18b2  movb RL5,[r4+#0x5315]
0a18b6  movb 0xe076,RL5
0a18ba  movbz r4,0xe075
0a18be  movb RL3,[r4+#0x5318]
0a18c2  movb 0xe077,RL3
0a18c6  movbz r4,RL5
0a18c8  mov 0xc10e,r4
0a18cc  movb RL4,0xe074
0a18d0  cmpb RL4,#0xfd
0a18d4  jmpr cc_NE,0x0a18e0
0a18d6  mov r7,#0x3f5c
0a18da  mov r8,#0x0
0a18de  jmpr cc_UC,0x0a18f8
0a18e0  LAB_0a18e0: calls 0x0a24a6
0a18e4  mov r4,#0xe078
0a18e8  movbz r5,0xe075
0a18ec  shl r5,#0x3
0a18ee  add r4,r5
0a18f0  calls 0x0df5d4
0a18f4  mov r7,r4
0a18f6  mov r8,r5
0a18f8  LAB_0a18f8: mov r9,#0x0
0a18fa  jmpr cc_UC,0x0a1912
0a18fc  LAB_0a18fc: mov r4,r9
0a18fe  mov r5,#0x0
0a1900  mov r10,r7
0a1902  mov r11,r8
0a1904  add r10,r4
0a1906  addc r11,r5
0a1908  exts r11, #0x1
0a190a  movb RL4,[r10]
0a190c  movb [r9+#0xc172],RL4
0a1910  add r9,#0x1
0a1912  LAB_0a1912: movbz r4,0xe076
0a1916  cmp r9,r4
0a1918  jmpr cc_C,0x0a18fc
0a191a  mov r4,#0x2
0a191c  add 0xc10e,r4
0a1920  LAB_0a1920: movb 0xc061,0xff1c
0a1924  movb RL4,#0x67
0a1928  movb 0xc170,RL4
0a192c  mov r4,0xc0f6
0a1930  movb RL5,[r4+#0x1]
0a1934  movb 0xc171,RL5
0a1938  bset 0xfd06.0x5
0a193a  jmpa cc_UC,0x0a1aaa
0a193e  LAB_0a193e: subb 0xe075,0xff1e
0a1942  movb RL4,0xe075
0a1946  cmpb RL4,#0x3
0a1948  jmpa cc_C,0x0a184a
0a194c  jmpa cc_UC,0x0a1aaa
0a1950  LAB_0a1950: movb 0xe074,0xff1e
0a1954  movb RL4,#0x12
0a1958  movb 0xc061,RL4
0a195c  jmpa cc_UC,0x0a1aaa
0a1960  LAB_0a1960: movbz r4,0xe077
0a1964  add r4,#0x2
0a1966  cmp r4,0xc0fc
0a196a  jmpa cc_NE,0x0a1aa2
0a196e  movbz r4,0xe075
0a1972  mov r5,#0x2
0a1974  shl r5,r4
0a1976  movbz r4,0xc05c
0a197a  and r4,r5
0a197c  cmp r4,#0x0
0a197e  jmpr cc_EQ,0x0a19a4
0a1980  mov r4,#0x2
0a1982  mov 0xc10e,r4
0a1986  mov r5,0xc0f6
0a198a  movb RL4,[r5+#0x1]
0a198e  movb 0xc171,RL4
0a1992  movb RL5,#0x67
0a1996  movb 0xc170,RL5
0a199a  movb 0xc061,0xff1c
0a199e  bset 0xfd06.0x5
0a19a0  jmpa cc_UC,0x0a1aaa
0a19a4  LAB_0a19a4: movb RL4,0xe074
0a19a8  cmpb RL4,#0xff
0a19ac  jmpr cc_NE,0x0a19ba
0a19ae  movb RL5,#0x22
0a19b2  movb 0xc061,RL5
0a19b6  jmpa cc_UC,0x0a1aaa
0a19ba  LAB_0a19ba: subb 0xe074,0xff1e
0a19be  mov r4,0xc0f6
0a19c2  movb RL5,[r4+#0x1]
0a19c6  cmpb RL5,0xe074
0a19ca  jmpr cc_NE,0x0a1a94
0a19cc  movb 0xc061,0xff1c
0a19d0  movb RL4,0xe074
0a19d4  cmpb RL4,#0xfe
0a19d8  jmpr cc_NE,0x0a19e4
0a19da  mov r7,#0x3f5c
0a19de  mov r8,#0x0
0a19e2  jmpr cc_UC,0x0a19f8
0a19e4  LAB_0a19e4: mov r4,#0xe078
0a19e8  movbz r5,0xe075
0a19ec  shl r5,#0x3
0a19ee  add r4,r5
0a19f0  calls 0x0df5d4
0a19f4  mov r7,r4
0a19f6  mov r8,r5
0a19f8  LAB_0a19f8: mov r9,#0x0
0a19fa  jmpr cc_UC,0x0a1a56
0a19fc  LAB_0a19fc: movbz r4,0xe076
0a1a00  mov r5,#0x0
0a1a02  mov r10,r9
0a1a04  mov r11,#0x0
0a1a06  add r10,r4
0a1a08  addc r11,r5
0a1a0a  mov r4,r7
0a1a0c  mov r5,r8
0a1a0e  add r4,r10
0a1a10  addc r5,r11
0a1a12  exts r5, #0x1
0a1a14  movb RL3,[r4]
0a1a16  mov r2,0xc0f6
0a1a1a  add r2,#0x2
0a1a1c  add r2,r9
0a1a1e  cmpb RL3,[r2]
0a1a20  jmpr cc_EQ,0x0a1a54
0a1a22  bset 0xfd06.0xf
0a1a24  mov r4,#0xa
0a1a26  mov 0xf830,r4
0a1a2a  movb RL4,0xd52e
0a1a2e  cmpb RL4,#0xa5
0a1a32  jmpr cc_EQ,0x0a1a4a
0a1a34  mov r4,#0xa5
0a1a38  mov 0xc122,r4
0a1a3c  mov r12,#0xd52e
0a1a40  mov r13,#0xc122
0a1a44  mov r14,#0x1
0a1a46  calls 0x09aad2
0a1a4a  LAB_0a1a4a: movb RL4,#0x35
0a1a4e  movb 0xc061,RL4
0a1a52  jmpr cc_UC,0x0a1a5e
0a1a54  LAB_0a1a54: add r9,#0x1
0a1a56  LAB_0a1a56: movbz r4,0xe077
0a1a5a  cmp r9,r4
0a1a5c  jmpr cc_C,0x0a19fc
0a1a5e  LAB_0a1a5e: movb RL4,0xc061
0a1a62  cmpb RL4,#0x0
0a1a64  jmpr cc_NE,0x0a1a9c
0a1a66  movb 0xc05c,0xff1c
0a1a6a  movbz r4,0xe075
0a1a6e  mov r5,#0x2
0a1a70  shl r5,r4
0a1a72  orb 0xc05c,RL5
0a1a76  mov r4,#0x2
0a1a78  mov 0xc10e,r4
0a1a7c  mov r5,0xc0f6
0a1a80  movb RL4,[r5+#0x1]
0a1a84  movb 0xc171,RL4
0a1a88  movb RL5,#0x67
0a1a8c  movb 0xc170,RL5
0a1a90  bset 0xfd06.0x5
0a1a92  jmpr cc_UC,0x0a1a9c
0a1a94  LAB_0a1a94: movb RL4,#0x22
0a1a98  movb 0xc061,RL4
0a1a9c  LAB_0a1a9c: movb 0xe074,0xff1e
0a1aa0  jmpr cc_UC,0x0a1aaa
0a1aa2  LAB_0a1aa2: movb RL4,#0x12
0a1aa6  movb 0xc061,RL4
0a1aaa  LAB_0a1aaa: mov r6,[r0+]
0a1aac  mov r7,[r0+]
0a1aae  mov r8,[r0+]
0a1ab0  mov r9,[r0+]
0a1ab2  rets
*/
