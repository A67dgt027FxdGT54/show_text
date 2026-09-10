
/*

    The MIT License (MIT)

    Copyright (c) 2026 A67dgt027FxdGT54 (https://www.luogu.com.cn/user/1417426)

    Permission is hereby granted, free of charge, to any person obtaining a copy of
    this software and associated documentation files (the "Software"), to deal in
    the Software without restriction, including without limitation the rights to
    use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
    the Software, and to permit persons to whom the Software is furnished to do so,
    subject to the following conditions:

    The above copyright notice and this permission notice shall be included in all
    copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
    FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
    COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
    IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
    CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

*/ 

#ifndef __A67_OpenGL_ext_show_text
#define __A67_OpenGL_ext_show_text

#ifndef __A67DEF_MAKE_UNIQUE
#define __A67DEF_MAKE_UNIQUE

template<typename T,typename... A>
std::unique_ptr<T> make_unique(A&&... a){return std::unique_ptr<T>(new T(std::forward<A>(a)...));}

#endif // __A67DEF_MAKE_UNIQUE

#ifndef __A67DEF_DEBUG_T
#define __A67DEF_DEBUG_T

struct A67_debug_t{
	A67_debug_t()=delete;
	A67_debug_t(const std::string& s){std::cout<<s<<"\n";}
};
struct A67_disabled_debug_t{
	A67_disabled_debug_t()=delete;
	A67_disabled_debug_t(const std::string& s){}
};
void A67_debug(const std::string& s){std::cout<<s<<"\n";}

# ifdef DEBUG_OUTPUT

#  define debug_t A67_debug_t 
#  define debug(qwq) A67_debug(qwq)

# else // DEBUG_OUTPUT

#  define debug_t A67_disabled_debug_t
#  define debug(qwq)

# endif // DEBUG_OUTPUT

#endif // __A67DEF_DEBUG

namespace ext_show_text_ns{
	using u16=unsigned short;
	char to_hex_char(u16 x);
	std::string to_hex(u16 x);
	std::string to_hex0(u16 x,u16 tgt);
	
	struct range_t{
		u16 s,e,w;
		u16 cmpr(u16 x);
	};
	struct ranges_t{
		std::vector<range_t> rgs;
		u16 get_w(u16 x);
	};
	
	std::vector<u16> utf8_to_utf16(const std::string& s);
	std::vector<u16> ansi_to_utf16(const std::string& s);
}

// void show_text(float offx,float y,float cw,int align,int w,string& con)
struct ascii_font_t{
	texture_t tx;
	mesh_buf_t mb;
	ascii_font_t(const std::string& _img_path);
	
	ascii_font_t();										//custom
	ascii_font_t(const ascii_font_t& other)				=delete;
	ascii_font_t(ascii_font_t&& other)					=delete;
	ascii_font_t& operator=(const ascii_font_t& other)	=delete;
    ascii_font_t& operator=(ascii_font_t&& other)		=delete;
};
struct unicode_glyph_t{
	texture_t tx[256];
	unsigned char tx_valid[32]; // 32 bytes = 256 bits
	unicode_glyph_t(const std::string& path,bool fallback);
	// @param path e.g. ext/show_text/unicode/default/normal/
	
	unicode_glyph_t()											=delete;
	unicode_glyph_t(const unicode_glyph_t& other)				=delete;
	unicode_glyph_t(unicode_glyph_t&& other)					=delete;
	unicode_glyph_t& operator=(const unicode_glyph_t& other)	=delete;
    unicode_glyph_t& operator=(unicode_glyph_t&& other)			=delete;
};
struct unicode_font_t{
	std::unique_ptr<unicode_glyph_t> normal,zh_tw,ja_jp;
	ext_show_text_ns::ranges_t w;
	
	unicode_font_t(const std::string& path);
	// @param path e.g. ext/show_text/unicode/default/
	
	unicode_font_t()										=delete;
	unicode_font_t(const unicode_font_t& other)				=delete;
	unicode_font_t(unicode_font_t&& other)					=delete;
	unicode_font_t& operator=(const unicode_font_t& other)	=delete;
    unicode_font_t& operator=(unicode_font_t&& other)		=delete;
};
struct text_style_t{
	vec4 fg_col,bg_col;
	float char_width;
	vec2 pos;
	int align, // -1: left, 0: mid, 1: right
	    box_size,
	    default_glyph; // 0-normal 1-zh_TW 2-ja_JP
	ascii_font_t* font;
	unicode_font_t* ufont;
	trans_t tr;  // for 3D
	text_style_t()=delete;
	text_style_t(ascii_font_t* f){font=f;}
	text_style_t(ascii_font_t* f,unicode_font_t* uf){font=f;ufont=uf;}
};

namespace ext_show_text_ns{
	shader_t sd("ext/show_text/show_text.vs","ext/show_text/show_text.fs");
	mesh_buf_t 	umb1(
					"ext/show_text/unicode/unicode1.ve",
					"ext/show_text/unicode/unicode.in",
					gle.draw_never_chg
				),
			   	umb2(
					"ext/show_text/unicode/unicode2.ve",
					"ext/show_text/unicode/unicode.in",
					gle.draw_never_chg
				);
	void show_text_ascii(gl_t& gl,const text_style_t& style,const std::string& con);
	void show_text_3d_ascii(gl_t& gl,const text_style_t& style,mat4 proj_mul_view,const std::string& con);
	
	void show_text_utf16(
		gl_t& gl,
		const text_style_t& style,
		const std::vector<unsigned short>& con
	);
	void show_text_3d_utf16(
		gl_t& gl,
		const text_style_t& style,
		mat4 proj_mul_view,
		const std::vector<unsigned short>& con
	);
	
	void show_text_utf8(gl_t& gl,const text_style_t& style,const std::string& con);
	void show_text_3d_utf8(gl_t& gl,const text_style_t& style,mat4 proj_mul_view,const std::string& con);
	void show_text_ansi(gl_t& gl,const text_style_t& style,const std::string& con);
	void show_text_3d_ansi(gl_t& gl,const text_style_t& style,mat4 proj_mul_view,const std::string& con);
}

#include "show_text.inl"

using ext_show_text_ns::show_text_ascii;
using ext_show_text_ns::show_text_3d_ascii;
using ext_show_text_ns::show_text_utf8;
using ext_show_text_ns::show_text_3d_utf8;
using ext_show_text_ns::show_text_ansi;
using ext_show_text_ns::show_text_3d_ansi;
#endif //__A67_OpenGL_ext_show_text
