#version 330 core
layout (location = 0) in vec3 v_pos;
layout (location = 1) in vec2 v_tex;
out vec2 t_tex;
uniform mat4 proj,model;
void main(){
	gl_Position=proj*model*vec4(v_pos,1.0f);
	t_tex=v_tex;
}
