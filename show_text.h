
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

// void show_text(float offx,float y,float cw,int align,int w,string& con)
struct ascii_font_t{
	texture_t tx;
	mesh_buf_t mb;
	ascii_font_t();
	ascii_font_t(const std::string& _img_path);
	ascii_font_t(const ascii_font_t& other)=delete;
	ascii_font_t(ascii_font_t&& other)=delete;
};
struct text_style_t{
	vec4 fg_col,bg_col;
	float char_width;
	vec2 pos;
	int align, // -1: left, 0: mid, 1: right
	    box_size;
	ascii_font_t* font;
	text_style_t()=delete;
	text_style_t(ascii_font_t* f){font=f;}
};

namespace ext_show_text_ns{
	shader_t sd("ext/show_text/show_text.vs","ext/show_text/show_text.fs");
	void show_text_ascii(gl_t& gl,const text_style_t& style,const std::string& con);
}

#include "show_text.inl"

using ext_show_text_ns::show_text_ascii;
#endif //__A67_OpenGL_ext_show_text
