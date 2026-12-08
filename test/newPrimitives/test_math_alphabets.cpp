#include "shared_test_utilities.h"

#include "formula/math_alphabets.h"

void test_ascii_latin()
    {
    ASSERT_EQ(to_base_char('A').codepoint, 'A');
    ASSERT_EQ(to_base_char('Z').codepoint, 'Z');
    ASSERT_EQ(to_base_char('a').codepoint, 'a');
    ASSERT_EQ(to_base_char('z').codepoint, 'z');
    ASSERT_TRUE(to_base_char('A').is_alphanumeric);
    ASSERT_FALSE(to_base_char('A').is_greek);

    ASSERT_EQ(apply_math_alphabet('A', MathAlphabet::Default), 0x1D434); // Mathematical Italic A
    ASSERT_EQ(apply_math_alphabet('a', MathAlphabet::Default), 0x1D44E); // Mathematical Italic a
    ASSERT_EQ(apply_math_alphabet('h', MathAlphabet::Default), 0x210E); // Planck constant h

    ASSERT_EQ(apply_math_alphabet('A', MathAlphabet::Upright), 'A');
    ASSERT_EQ(apply_math_alphabet('z', MathAlphabet::Upright), 'z');

    ASSERT_EQ(apply_math_alphabet('A', MathAlphabet::Bold), 0x1D400);
    ASSERT_EQ(apply_math_alphabet('z', MathAlphabet::Bold), 0x1D433);

    ASSERT_EQ(apply_math_alphabet('A', MathAlphabet::BoldItalic), 0x1D468);
    ASSERT_EQ(apply_math_alphabet('z', MathAlphabet::BoldItalic), 0x1D49B);
    }

void test_bmp_holes()
    {
    ASSERT_EQ(apply_math_alphabet('B', MathAlphabet::Script), 0x212C); // Script B
    ASSERT_EQ(apply_math_alphabet('E', MathAlphabet::Script), 0x2130); // Script E
    ASSERT_EQ(apply_math_alphabet('F', MathAlphabet::Script), 0x2131); // Script F
    ASSERT_EQ(apply_math_alphabet('H', MathAlphabet::Script), 0x210B); // Script H
    ASSERT_EQ(apply_math_alphabet('I', MathAlphabet::Script), 0x2110); // Script I
    ASSERT_EQ(apply_math_alphabet('L', MathAlphabet::Script), 0x2112); // Script L
    ASSERT_EQ(apply_math_alphabet('M', MathAlphabet::Script), 0x2133); // Script M
    ASSERT_EQ(apply_math_alphabet('R', MathAlphabet::Script), 0x211B); // Script R
    ASSERT_EQ(apply_math_alphabet('e', MathAlphabet::Script), 0x212F); // Script e
    ASSERT_EQ(apply_math_alphabet('g', MathAlphabet::Script), 0x210A); // Script g
    ASSERT_EQ(apply_math_alphabet('o', MathAlphabet::Script), 0x2134); // Script o

    ASSERT_EQ(apply_math_alphabet('C', MathAlphabet::Fraktur), 0x212D);
    ASSERT_EQ(apply_math_alphabet('H', MathAlphabet::Fraktur), 0x210C);
    ASSERT_EQ(apply_math_alphabet('I', MathAlphabet::Fraktur), 0x2111);
    ASSERT_EQ(apply_math_alphabet('R', MathAlphabet::Fraktur), 0x211C);
    ASSERT_EQ(apply_math_alphabet('Z', MathAlphabet::Fraktur), 0x2128);

    ASSERT_EQ(apply_math_alphabet('C', MathAlphabet::DoubleStruck), 0x2102);
    ASSERT_EQ(apply_math_alphabet('H', MathAlphabet::DoubleStruck), 0x210D);
    ASSERT_EQ(apply_math_alphabet('N', MathAlphabet::DoubleStruck), 0x2115);
    ASSERT_EQ(apply_math_alphabet('P', MathAlphabet::DoubleStruck), 0x2119);
    ASSERT_EQ(apply_math_alphabet('Q', MathAlphabet::DoubleStruck), 0x211A);
    ASSERT_EQ(apply_math_alphabet('R', MathAlphabet::DoubleStruck), 0x211D);
    ASSERT_EQ(apply_math_alphabet('Z', MathAlphabet::DoubleStruck), 0x2124);

    ASSERT_EQ(to_base_char(0x210E).codepoint, 'h');
    ASSERT_EQ(apply_math_alphabet(0x210E, MathAlphabet::Default), 0x210E);
    ASSERT_EQ(apply_math_alphabet(0x210E, MathAlphabet::Bold), 0x1D421); // Bold h

    ASSERT_FALSE(to_base_char(0x211C).is_alphanumeric); // \Re (Fraktur R)
    ASSERT_EQ(apply_math_alphabet(0x211C, MathAlphabet::Default), 0x211C); // preserved as \Re
    ASSERT_FALSE(to_base_char(0x2111).is_alphanumeric); // \Im (Fraktur I)
    ASSERT_EQ(apply_math_alphabet(0x2111, MathAlphabet::Default), 0x2111); // preserved as \Im
    ASSERT_FALSE(to_base_char(0x211D).is_alphanumeric); // \mathbb{R}
    ASSERT_EQ(apply_math_alphabet(0x211D, MathAlphabet::Default), 0x211D);
    }

void test_idempotency_and_plane1_input()
    {
    uint32_t italic_x = 0x1D465;
    ASSERT_EQ(to_base_char(italic_x).codepoint, 'x');

    uint32_t bold_x = apply_math_alphabet(italic_x, MathAlphabet::Bold);
    ASSERT_EQ(bold_x, 0x1D431); // Bold x

    uint32_t bb_x = apply_math_alphabet(bold_x, MathAlphabet::DoubleStruck);
    ASSERT_EQ(bb_x, 0x1D569); // Double-struck x

    ASSERT_EQ(apply_math_alphabet(bold_x, MathAlphabet::Bold), bold_x);
    }

void test_digits()
    {
    ASSERT_EQ(to_base_char('0').codepoint, '0');
    ASSERT_EQ(to_base_char('9').codepoint, '9');

    ASSERT_EQ(apply_math_alphabet('0', MathAlphabet::Default), '0');
    ASSERT_EQ(apply_math_alphabet('5', MathAlphabet::Default), '5');
    ASSERT_EQ(apply_math_alphabet('5', MathAlphabet::Italic), '5');

    ASSERT_EQ(apply_math_alphabet('0', MathAlphabet::Bold), 0x1D7CE);
    ASSERT_EQ(apply_math_alphabet('9', MathAlphabet::Bold), 0x1D7D7);

    ASSERT_EQ(apply_math_alphabet('0', MathAlphabet::DoubleStruck), 0x1D7D8);
    ASSERT_EQ(apply_math_alphabet('9', MathAlphabet::DoubleStruck), 0x1D7E1);

    ASSERT_EQ(to_base_char(0x1D7D3).codepoint, '5'); // Bold 5
    ASSERT_EQ(to_base_char(0x1D7DF).codepoint, '7'); // Double-struck 7
    }

void test_greek()
    {
    ASSERT_TRUE(to_base_char(0x0391).is_greek); // Alpha
    ASSERT_TRUE(to_base_char(0x03A9).is_greek); // Omega

    ASSERT_TRUE(to_base_char(0x03B1).is_greek); // alpha
    ASSERT_TRUE(to_base_char(0x03C9).is_greek); // omega

    ASSERT_EQ(apply_math_alphabet(0x0391, MathAlphabet::Default), 0x0391); // Upright Alpha
    ASSERT_EQ(apply_math_alphabet(0x03A9, MathAlphabet::Default), 0x03A9); // Upright Omega
    ASSERT_EQ(apply_math_alphabet(0x03B1, MathAlphabet::Default), 0x1D6FC); // Italic alpha: 0x1D6E2 + 26 = 0x1D6FC

    ASSERT_EQ(apply_math_alphabet(0x0391, MathAlphabet::Bold), 0x1D6A8); // Bold Capital Alpha
    ASSERT_EQ(apply_math_alphabet(0x03B1, MathAlphabet::Bold), 0x1D6C2); // Bold Small Alpha

    ASSERT_EQ(to_base_char(0x1D6A8).codepoint, 0x0391);
    ASSERT_EQ(to_base_char(0x1D6C2).codepoint, 0x03B1);
    ASSERT_EQ(to_base_char(0x1D6FC).codepoint, 0x03B1); // Italic alpha back to base alpha

    ASSERT_EQ(apply_math_alphabet(0x2202, MathAlphabet::Default), 0x2202); // Upright \partial
    ASSERT_EQ(apply_math_alphabet(0x2207, MathAlphabet::Default), 0x2207); // Upright \nabla
    ASSERT_EQ(apply_math_alphabet(0x2202, MathAlphabet::Bold), 0x1D6DB); // Bold \partial
    ASSERT_EQ(apply_math_alphabet(0x2202, MathAlphabet::BoldItalic), 0x1D74F); // Bold Italic \partial
    ASSERT_EQ(apply_math_alphabet(0x2207, MathAlphabet::Bold), 0x1D6C1); // Bold \nabla
    ASSERT_EQ(apply_math_alphabet(0x2207, MathAlphabet::BoldItalic), 0x1D735); // Bold Italic \nabla

    ASSERT_EQ(apply_math_alphabet(0x1D6E4, MathAlphabet::Default), 0x1D6E4); // Plane 1 Italic Gamma preserved
    ASSERT_EQ(apply_math_alphabet(0x1D6FC, MathAlphabet::Default), 0x1D6FC); // Plane 1 Italic alpha preserved
    ASSERT_EQ(apply_math_alphabet(0x1D458, MathAlphabet::Default), 0x1D458); // Plane 1 Italic k preserved
    }

void test_slanted_math_codepoints()
    {
    ASSERT_TRUE(is_slanted_math_codepoint(0x1D434)); // Italic A
    ASSERT_TRUE(is_slanted_math_codepoint(0x1D44B)); // Italic X
    ASSERT_TRUE(is_slanted_math_codepoint(0x1D467)); // Italic z
    ASSERT_TRUE(is_slanted_math_codepoint(0x210E)); // Planck h
    ASSERT_TRUE(is_slanted_math_codepoint(0x1D468)); // Bold Italic A
    ASSERT_TRUE(is_slanted_math_codepoint(0x1D49C)); // Script A
    ASSERT_TRUE(is_slanted_math_codepoint(0x212C)); // Script B (BMP)
    ASSERT_TRUE(is_slanted_math_codepoint(0x2112)); // Script L (BMP)
    ASSERT_TRUE(is_slanted_math_codepoint(0x2134)); // Script o (BMP)
    ASSERT_TRUE(is_slanted_math_codepoint(0x1D503)); // Bold Script z
    ASSERT_TRUE(is_slanted_math_codepoint(0x1D608)); // Sans-Serif Italic A
    ASSERT_TRUE(is_slanted_math_codepoint(0x1D66F)); // Sans-Serif Bold Italic z
    ASSERT_TRUE(is_slanted_math_codepoint(0x1D6A4)); // Italic dotless i
    ASSERT_TRUE(is_slanted_math_codepoint(0x1D6A5)); // Italic dotless j
    ASSERT_TRUE(is_slanted_math_codepoint(0x1D6E2)); // Italic Alpha
    ASSERT_TRUE(is_slanted_math_codepoint(0x1D6FC)); // Italic alpha
    ASSERT_TRUE(is_slanted_math_codepoint(0x1D71C)); // Bold Italic Alpha
    ASSERT_TRUE(is_slanted_math_codepoint(0x1D755)); // Bold Italic varpi
    ASSERT_TRUE(is_slanted_math_codepoint(0x1D790)); // Sans-Serif Bold Italic Alpha
    ASSERT_TRUE(is_slanted_math_codepoint(0x1D7C9)); // Sans-Serif Bold Italic varpi

    ASSERT_FALSE(is_slanted_math_codepoint('A'));
    ASSERT_FALSE(is_slanted_math_codepoint('f'));
    ASSERT_FALSE(is_slanted_math_codepoint('z'));
    ASSERT_FALSE(is_slanted_math_codepoint('0'));
    ASSERT_FALSE(is_slanted_math_codepoint(0x0391)); // Upright Alpha
    ASSERT_FALSE(is_slanted_math_codepoint(0x2202)); // \partial
    ASSERT_FALSE(is_slanted_math_codepoint(0x2207)); // \nabla
    ASSERT_FALSE(is_slanted_math_codepoint(0x1D400)); // Bold A
    ASSERT_FALSE(is_slanted_math_codepoint(0x1D433)); // Bold z
    ASSERT_FALSE(is_slanted_math_codepoint(0x1D504)); // Fraktur A
    ASSERT_FALSE(is_slanted_math_codepoint(0x211C)); // Fraktur R
    ASSERT_FALSE(is_slanted_math_codepoint(0x1D538)); // Double-struck A
    ASSERT_FALSE(is_slanted_math_codepoint(0x211D)); // Double-struck R
    ASSERT_FALSE(is_slanted_math_codepoint(0x1D5A0)); // Sans-Serif A
    ASSERT_FALSE(is_slanted_math_codepoint(0x1D5D4)); // Sans-Serif Bold A
    ASSERT_FALSE(is_slanted_math_codepoint(0x1D670)); // Monospace A
    ASSERT_FALSE(is_slanted_math_codepoint(0x1D6A8)); // Bold Alpha
    ASSERT_FALSE(is_slanted_math_codepoint(0x1D6C2)); // Bold alpha
    ASSERT_FALSE(is_slanted_math_codepoint(0x1D756)); // Sans-Serif Bold Alpha
    ASSERT_FALSE(is_slanted_math_codepoint(0x1D7CE)); // Bold digit 0
    }

int main()
    {
    test_ascii_latin();
    test_bmp_holes();
    test_idempotency_and_plane1_input();
    test_digits();
    test_greek();
    test_slanted_math_codepoints();

    return TestUtils::exit_code();
    }
