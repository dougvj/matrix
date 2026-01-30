
#define GALAXY

__constant float G = 6.673e-11f;
__constant float E = 2.71828183;
__constant float PI = 3.14159265;

float4 gForce(float4 pos1, float4 pos2) {
	float4 d1 = pos2 - pos1;
	d1.w = 0;
	float d = dot(d1, d1);
	if (d < 10000) return 0;
	float force = (pos1.w * pos2.w * G) / d;
	return normalize(d1) * force;
}

float4 gForceDisk(float4 p, float4 ph, float r) {
	float4 d1 = ph - p;
	d1.w = 0;
	float d = length(d1);
	if (d > r) {
		return gForce(p, ph);
	}
	else {
		return normalize(d1) * ((ph.w * r) / (PI * r * r));
	}
}

__kernel void physics_kern(float dt,
						   float bulge_m,
						   float halo_m,
						   float halo_r,
						 __global float4* pos,
						 __global float4* new_pos,
						 __global float4* vel,
						 __global float4* new_vel,
						 __global float4* acc,
						 __global float4* new_acc,
					   	 __local float4* pblock) {
	int gti = get_global_id(0);
	int ti = get_local_id(0);
	
	int n = get_global_size(0);
	int nt = get_local_size(0);
	int nb = n/nt;
	
	float4 p = pos[gti];
	float4 f = (float4)(0.0f, 0.0f, 0.0f, 0.0f);
	float4 m = (float4)(p.w, p.w, p.w, 0.0f);
	float4 old_a = acc[gti];
	old_a.w = 0;
	float4 old_v = vel[gti];
	old_v.w = 0;
	for(int jb=0; jb < nb; jb++) {
		pblock[ti] = pos[jb*nt+ti];
		barrier(CLK_LOCAL_MEM_FENCE);
		for (int j = 0; j < nt; j++) {
			if (j == ti) continue;
			float4 p2 = pblock[j];
			float4 tf = gForce(p, p2);
			if (isnan(tf.x)) tf = 0;
			f +=tf;
		}
		barrier(CLK_LOCAL_MEM_FENCE);	
	}
	
	#ifdef GALAXY
	float4 bulge_force = gForce(p, (float4)(0.0f, 0.0f, 0.0f, bulge_m));
	float4 halo_force = gForceDisk(p, (float4)(0.0f, 0.0f, 0.0f, halo_m), halo_r);
	f += bulge_force + halo_force;
	#endif	

	float4 a = f / m;
	float4 v = old_v + (a + old_a) * .5f * dt;
	new_pos[gti] = p + v * dt + a * dt * dt * .5f;
	new_pos[gti].w = p.w;
	new_vel[gti] = v;
	new_acc[gti] = a;
}
