ascii_font_t::ascii_font_t(): 
	tx("ext/show_text/ascii/ascii.png",0,14),
	mb("ext/show_text/ascii/ascii.ve","ext/show_text/ascii/ascii.in",gle.draw_never_chg){
		tx.fil(gle.tex_fil_pixel,gle.tex_fil_pixel);
	}
	
ascii_font_t::ascii_font_t(const std::string& _img_path): tx(_img_path.c_str(),0,14){
	tx.fil(gle.tex_fil_pixel,gle.tex_fil_pixel);
	float aspect=(float)(tx.ph>>3)/(float)(tx.pw>>4);
	mb._ve.mloc=2;
	mb._ve.siz={3,2};
	for(int i=0;i<128;i++){
		float xs=(float)(i&15)/16.0f;
		float xe=xs+0.0625f;
		float ys=(float)((i>>4)^7)/8.0f;
		float ye=ys+0.125f;
		float h=0.5f*aspect,z=-0.5f,w=0.5f;
		mb._ve.append({
			-w,-h,z,xs,ys,
			 w,-h,z,xe,ys,
			 w, h,z,xe,ye,
			-w, h,z,xs,ye
		});
		mb._in.append({
			4u*i,   4u*i+1u,4u*i+3u,
			4u*i+1u,4u*i+2u,4u*i+3u
		});
	}
	mb.upload(gle.draw_never_chg);
}

namespace ext_show_text_ns{

void show_text_ascii(gl_t& gl,const text_style_t& style,const std::string& con){
	style.font->mb.bind();
	style.font->tx.bind();
	sd.use();
	mat4 projec=ortho(-gl.winw/2.0f,gl.winw/2.0f,-gl.winh/2.0f,gl.winh/2.0f,0.1f,2.1f);
	for(int j=0;j<con.length();j++){
		char g=con[j];
		int i=g;

		trans_t tr;
		switch(style.align){
			case(-1):{
				tr.trans(vec3(
					((float)(1-style.box_size)/2.0f+j)*style.char_width+style.pos.x,
					style.pos.y,0.0f
				));
				break;
			}
			case(0):{
				tr.trans(vec3(
					(((float)(1-(signed)con.length()))/2.0f+j)*style.char_width+style.pos.x,
					style.pos.y,0.0f
				));
				break;
			}
			case(1):{
				tr.trans(vec3(
					((float)(style.box_size-1)/2.0f-(signed)con.length()+j+1.0f)*style.char_width+style.pos.x,
					style.pos.y,0.0f
				));
				break;
			}
		}
//		;

		tr.scale(vec3(style.char_width,style.char_width,1.0f));
//		tr.scale(20.0f);
		sd.seti("tex",14);
		sd.setm4("proj",projec);
		sd.setm4("model",tr.matr());
		sd.set4f("fg_col",style.fg_col);
		sd.set4f("bg_col",style.bg_col);

		gl.triangle(i*2,2);
	}
}

}
