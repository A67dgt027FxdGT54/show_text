#version 330 core
in vec2 t_tex;
uniform sampler2D tex;
uniform vec4 fg_col,bg_col;
out vec4 fcol;
void main(){
	vec4 tcol=texture(tex,t_tex);
	fcol=mix(bg_col,fg_col,tcol.r*tcol.a);
}
