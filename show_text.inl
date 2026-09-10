namespace ext_show_text_ns{
	char to_hex_char(u16 x){
		return x<10?x+48:x+55;
	}
	std::string to_hex(u16 x){
		std::string res="";
		for(;x;x>>=4){
			res=to_hex_char(x&15)+res;
		}
		return res;
	}
	std::string to_hex0(u16 x,u16 tgt){
		std::string hex=to_hex(x);
		std::string res;
		if(hex.length()<tgt) res=std::string(tgt-hex.length(),'0')+hex;
		else res=hex;
		return res;
	}
	u16 to_u16_char(char c){
		return c<65?c-48:c-55;
	}
	u16 to_u16(std::string h){
		u16 res=0;
		for(char c:h){
			res=(res<<4)|to_u16_char(c);
		}
		return res;
	}
	
	u16 range_t::cmpr(u16 x){
		if(x<s) return 0; // x is less
		else if(s<=x && x<=e) return 1; // x is in
		else /*e<x*/ return 2; // x is greater
	}
	u16 ranges_t::get_w(u16 x){ // return 0 for not_in
		if(!rgs.size()) return 0;
		short l=0, r=rgs.size()-1;
		while(l<=r){
			u16 mid=(l+r) >> 1;
			switch (rgs[mid].cmpr(x)) {
				case 1:
					return rgs[mid].w;
				case 0:
					r=mid-1;
					break;
				case 2:
					l=mid+1;
					break;
			}
		}
		return 0;
	}

	std::vector<u16> utf8_to_utf16__(const std::string& s){
		std::vector<u16> res;
		u16 tmp=0;
		u16 ge=0,le=0,cur=0;
		for(unsigned char c:s){
			if(((c^0x80)&0x80)==0x80){ // 0xxxxxxx ^ 10000000 = 1xxxxxxx & 10000000 = 10000000
				res.push_back(c);
			}
			else if(((c^0x80)&0xE0)==0xE0){ // 110xxxxx ^ 00100000 = 111xxxxx & 11100000 = 11100000
				if(!le){
					ge=1;
					cur=0;
					tmp=(c&0x1F)<<6;
				}
				else{
					tmp|=(c&0x1F)<<6;
					res.push_back(tmp);
					cur=0;
					le=0;
					tmp=0;
				}
			}
			else if(((c^0x10)&0xF0)==0xF0){ // 1110xxxx ^ 00010000 = 1111xxxx & 11110000 = 11110000
				if(!le){
					ge=1;
					cur=1;
					tmp=(c&0x0F)<<12;
				}
				else{
					tmp|=(c&0x0F)<<12;
					res.push_back(tmp);
					cur=0;
					le=0;
					tmp=0;
				}
			}
			else if(((c^0x08)&0xF8)==0xF8){ // 11110xxx ^ 00001000 = 11111xxx & 11111000 = 11111000 Beyond BMP is invalid
				if(!le){
					ge=1;
					cur=2;
					tmp=0;
				}
				else{
					cur=0;
					le=0;
					tmp=0;
				}
			}
			else if(((c^0x40)&0xC0)==0xC0){ // 10xxxxxx ^ 01000000 = 11xxxxxx & 11000000 = 11000000
				if(ge){
					tmp|=(c&0x3F)<<(cur*6);
					if(cur==0){
						res.push_back(tmp);
						ge=0;
						tmp=0;
					}
					else{
						cur--;
					}
				}
				else{
					if(!le){
						le=1;
						cur=0;
						tmp=0;
					}
					tmp|=(c&0x3F)<<(cur*6);
					cur++;
				}
			}
		}
		return res;
	}
	std::vector<u16> utf8_to_utf16(const std::string& s){
		if(s.empty()) return {};
		int wstrlen=MultiByteToWideChar(CP_UTF8,0,s.c_str(),-1,nullptr,0);
		if(wstrlen==0) return {};
		std::vector<wchar_t> wbuf(wstrlen);
		if(MultiByteToWideChar(CP_UTF8,0,s.c_str(),-1,wbuf.data(),wstrlen)==0) return {};
		std::vector<u16> res(wstrlen-1);
		for(int i=0;i<wstrlen-1;i++) res.push_back(static_cast<u16>(wbuf[i]));
		return res;
	}
	std::vector<u16> ansi_to_utf16(const std::string& s){
		if(s.empty()) return {};
		int wstrlen=MultiByteToWideChar(936,0,s.c_str(),-1,nullptr,0);
		if(wstrlen==0) return {};
		std::vector<wchar_t> wbuf(wstrlen);
		if(MultiByteToWideChar(936,0,s.c_str(),-1,wbuf.data(),wstrlen)==0) return {};
		std::vector<u16> res(wstrlen-1);
		for(int i=0;i<wstrlen-1;i++) res.push_back(static_cast<u16>(wbuf[i]));
		return res;
	}
}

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

unicode_glyph_t::unicode_glyph_t(const std::string& path, bool fallback){ 
	memset(tx_valid,0x00,sizeof tx_valid);
	std::string meta_path=path+"meta.txt";
	std::ifstream meta(meta_path.c_str());
	glm::u16 seg_cnt;
	meta>>seg_cnt;
	ext_show_text_ns::ranges_t seg;
	while(seg_cnt--){
		std::string s,e;
		meta>>s>>e;
		ext_show_text_ns::range_t rg;
		rg.s = ext_show_text_ns::to_u16(s);
		rg.e = ext_show_text_ns::to_u16(e);
		rg.w = 1;
		seg.rgs.push_back(rg);
	}
	debug("while() over");
	for(glm::u16 page=0x00;page<=0xFF;page++){
		if(seg.get_w(page)==1){
			tx_valid[page>>3] |= 1<<(page&7);
			std::string tx_path = path + "glyph_" + ext_show_text_ns::to_hex0(page,2) + ".png";
			debug(tx_path);
			tx[page].build(tx_path.c_str(),0,14);
			tx[page].fil(gle.tex_fil_pixel,gle.tex_fil_pixel);
		}
		else{
			debug("no glyph "+ext_show_text_ns::to_hex0(page,2));
			if(fallback){
				debug("fallback");
				tx_valid[page>>3] |= 1<<(page&7);
				tx[page].build("ext/show_text/unicode/notfound.png",0,14);
				tx[page].fil(gle.tex_fil_pixel,gle.tex_fil_pixel);
			}
		}
		debug("end");
	}
}

unicode_font_t::unicode_font_t(const std::string& path){ 
	debug("load normal glyph");
	normal=make_unique<unicode_glyph_t>(path+"normal/",1);
	debug("load zh_TW glyph");
	zh_tw=make_unique<unicode_glyph_t>(path+"zh_TW/",0);
	ja_jp=make_unique<unicode_glyph_t>(path+"ja_JP/",0);
	
	std::string w_path=path+"width.txt";
	std::ifstream w_in(w_path.c_str());
	
	std::string s,e;
	unsigned short w_;
	while(w_in>>s){
		w_in>>e>>w_;
		ext_show_text_ns::range_t r;
		r.s = ext_show_text_ns::to_u16(s);
		r.e = ext_show_text_ns::to_u16(e);
		r.w = w_;
		w.rgs.push_back(r);
	}
	debug("w.rgs.size: "+std::to_string(w.rgs.size()));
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

void show_text_3d_ascii(gl_t& gl,const text_style_t& style,mat4 proj_mul_view,const std::string& con){
	style.font->mb.bind();
	style.font->tx.bind();
	sd.use();
	for(int j=0;j<con.length();j++){
		char g=con[j];
		int i=g;

		trans_t tr,tr_z20;
		tr_z20.trans(vec3(0.0f,0.0f,0.5f));
		
		switch(style.align){
			case(-1):{
				tr.trans(vec3(
					((float)(1-style.box_size)/2.0f+j)*style.char_width,
					0.0f,0.0f
				));
				break;
			}
			case(0):{
				tr.trans(vec3(
					(((float)(1-(signed)con.length()))/2.0f+j)*style.char_width,
					0.0f,0.0f
				));
				break;
			}
			case(1):{
				tr.trans(vec3(
					((float)(style.box_size-1)/2.0f-(signed)con.length()+j+1.0f)*style.char_width,
					0.0f,0.0f
				));
				break;
			}
		}
//		;

		tr.scale(vec3(style.char_width,style.char_width,1.0f));
//		tr.scale(20.0f);
		sd.seti("tex",14);
		sd.setm4("proj",proj_mul_view);
		/*  First, change z from -0.5 (in mesh file) to 0
		 *  Second, calc pos of this char
		 *  Finally, translate, scale, and rotate the str to the pos in style.
		 */
		sd.setm4("model",style.tr.matr()*tr.matr()*tr_z20.matr());
		sd.set4f("fg_col",style.fg_col);
		sd.set4f("bg_col",style.bg_col);

		gl.triangle(i*2,2);
	}
}

void show_text_utf16(gl_t& gl,const text_style_t& style,const std::vector<unsigned short>& con){
//	debug("show_text_utf16");
	if(!style.ufont) return;
//	debug("style.ufont");
	sd.use();
	mat4 projec=ortho(-gl.winw/2.0f,gl.winw/2.0f,-gl.winh/2.0f,gl.winh/2.0f,0.1f,2.1f);
	int tot_len=0;
	int glyph=style.default_glyph;  // 0-normal 1-zh_TW 2-ja_JP
	for(int j=0;j<con.size();j++){
		tot_len+=style.ufont->w.get_w(con[j]);
	}
	float cur_l;
	switch(style.align){
		case -1: 
			cur_l=style.pos.x-((float)(style.box_size)/2.0f)*style.char_width;
			break;
		case 0:
			cur_l=style.pos.x-((float)(tot_len)/2.0f)*style.char_width;
			break;
		case 1:
			cur_l=style.pos.x-(
				(float)(tot_len)-(float)(style.box_size)/2.0f
			)*style.char_width;
			break;
	}
	for(int j=0;j<con.size();j++){
		int this_len=style.ufont->w.get_w(con[j]);
		if(this_len==0){
			if(con[j]==0x001C){ // FS-normal
				glyph=0;
			}
			else if(con[j]==0x001D){ // GS-zh_TW
				glyph=1;
			}
			else if(con[j]==0x001E){ // RS-ja_JP
				glyph=2;
			}
			else if(con[j]==0x001F){ // US-default
				glyph=style.default_glyph;
			}
			continue;
		}
		trans_t tr;
		float cur_x=cur_l+(this_len*style.char_width)/2.0f;
		tr.trans(vec3(cur_x,style.pos.y,0));
		tr.scale(vec3(style.char_width,style.char_width,1.0f));
		cur_l+=this_len*style.char_width;
		if(this_len==1){
			umb1.bind();
		}
		else{
			umb2.bind();
		}
		if(glyph==1 && ( style.ufont->zh_tw->tx_valid[con[j]>>11] & (1<<((con[j]>>8)&7)) )){
			style.ufont->zh_tw->tx[con[j]>>8].bind();
		}
		else if(glyph==2 && ( style.ufont->ja_jp->tx_valid[con[j]>>11] & (1<<((con[j]>>8)&7)) )){
			style.ufont->ja_jp->tx[con[j]>>8].bind();
		}
		else{ // glyph==0 || fallback
			style.ufont->normal->tx[con[j]>>8].bind();
		}
		sd.seti("tex",14);
		sd.setm4("proj",projec);
		sd.setm4("model",tr.matr());
		sd.set4f("fg_col",style.fg_col);
		sd.set4f("bg_col",style.bg_col);
		gl.triangle((con[j]&0xFF)*2,2);
	}
}

void show_text_3d_utf16(gl_t& gl,const text_style_t& style,mat4 proj_mul_view,const std::vector<unsigned short>& con){
//	debug("show_text_utf16");
	if(!style.ufont) return;
//	debug("style.ufont");
	sd.use();
	int tot_len=0;
	int glyph=style.default_glyph;  // 0-normal 1-zh_TW 2-ja_JP
	for(int j=0;j<con.size();j++){
		tot_len+=style.ufont->w.get_w(con[j]);
	}
	float cur_l;
	switch(style.align){
		case -1: 
			cur_l=-((float)(style.box_size)/2.0f)*style.char_width;
			break;
		case 0:
			cur_l=-((float)(tot_len)/2.0f)*style.char_width;
			break;
		case 1:
			cur_l=-(
				(float)(tot_len)-(float)(style.box_size)/2.0f
			)*style.char_width;
			break;
	}
	for(int j=0;j<con.size();j++){
		int this_len=style.ufont->w.get_w(con[j]);
		if(this_len==0){
			if(con[j]==0x001C){ // FS-normal
				glyph=0;
			}
			else if(con[j]==0x001D){ // GS-zh_TW
				glyph=1;
			}
			else if(con[j]==0x001E){ // RS-ja_JP
				glyph=2;
			}
			else if(con[j]==0x001F){ // US-default
				glyph=style.default_glyph;
			}
			continue;
		}
		trans_t tr,tr_z20;
		float cur_x=cur_l+(this_len*style.char_width)/2.0f;
		tr.trans(vec3(cur_x,0.0f,0.0f));
		tr.scale(vec3(style.char_width,style.char_width,1.0f));
		tr_z20.trans(vec3(0.0f,0.0f,0.5f));
		cur_l+=this_len*style.char_width;
		if(this_len==1){
			umb1.bind();
		}
		else{
			umb2.bind();
		}
		if(glyph==1 && ( style.ufont->zh_tw->tx_valid[con[j]>>11] & (1<<((con[j]>>8)&7)) )){
			style.ufont->zh_tw->tx[con[j]>>8].bind();
		}
		else if(glyph==2 && ( style.ufont->ja_jp->tx_valid[con[j]>>11] & (1<<((con[j]>>8)&7)) )){
			style.ufont->ja_jp->tx[con[j]>>8].bind();
		}
		else{ // glyph==0 || fallback
			style.ufont->normal->tx[con[j]>>8].bind();
		}
		sd.seti("tex",14);
		sd.setm4("proj",proj_mul_view);
		sd.setm4("model",style.tr.matr()*tr.matr()*tr_z20.matr());
		sd.set4f("fg_col",style.fg_col);
		sd.set4f("bg_col",style.bg_col);
		gl.triangle((con[j]&0xFF)*2,2);
	}
}

void show_text_utf8(gl_t& gl,const text_style_t& style,const std::string& con){
	auto utf16=ext_show_text_ns::utf8_to_utf16(con);
	show_text_utf16(gl,style,utf16);
}
void show_text_3d_utf8(gl_t& gl,const text_style_t& style,mat4 proj_mul_view,const std::string& con){
	auto utf16=ext_show_text_ns::utf8_to_utf16(con);
	show_text_3d_utf16(gl,style,proj_mul_view,utf16);
}

void show_text_ansi(gl_t& gl,const text_style_t& style,const std::string& con){
	auto utf16=ext_show_text_ns::ansi_to_utf16(con);
	show_text_utf16(gl,style,utf16);
}
void show_text_3d_ansi(gl_t& gl,const text_style_t& style,mat4 proj_mul_view,const std::string& con){
	auto utf16=ext_show_text_ns::ansi_to_utf16(con);
	show_text_3d_utf16(gl,style,proj_mul_view,utf16);
}
}
