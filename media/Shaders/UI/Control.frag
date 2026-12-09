#version 330



struct BoxF2
{
	vec2	Min;
	vec2	Max;
};
vec2 center(BoxF2 box)
{
	return (box.Max + box.Min) / 2;
}
vec2 size(BoxF2 box)
{
	return (box.Max - box.Min);
}

struct PixelSize
{
	vec2 Full;
	vec2 Half;
};
struct sDisplaySize
{
	vec2 Ratio;
	PixelSize Window;
	PixelSize Buffer;
};

uniform sDisplaySize DisplaySize;





in Vert_UI
{
	vec2	Pos;
	BoxF2	Box;
	vec4	Color;
	BoxF2	Bound;
} fs_inn;

out vec4 Pixel;





const vec4 boarder_col[4] = vec4[4](
	vec4(0, 0, 0, 1),
	vec4(1, 0, 0, 1),
	vec4(0, 1, 0, 1),
	vec4(0, 0, 1, 1)
);

const float BoarderFactor = 0.05;

const float boarder_factor[4] = float[4](
	1.0f + BoarderFactor * 1,
	1.0f + BoarderFactor * 2,
	1.0f - BoarderFactor * 1,
	1.0f - BoarderFactor * 2
);

const float BoarderSize = 2; // this should be given to Shader

void main()
{
	if (fs_inn.Pos.x < fs_inn.Bound.Min.x) { discard; }
	if (fs_inn.Pos.y < fs_inn.Bound.Min.y) { discard; }
	if (fs_inn.Pos.x > fs_inn.Bound.Max.x) { discard; }
	if (fs_inn.Pos.y > fs_inn.Bound.Max.y) { discard; }

	BoxF2 diff;
	diff.Min = fs_inn.Pos - fs_inn.Box.Min;
	diff.Max = fs_inn.Box.Max - fs_inn.Pos;

	float boarder_value[4];
	boarder_value[0] = clamp(1 - (diff.Min.x / BoarderSize), 0.0f, 1.0f);
	boarder_value[1] = clamp(1 - (diff.Min.y / BoarderSize), 0.0f, 1.0f);
	boarder_value[2] = clamp(1 - (diff.Max.x / BoarderSize), 0.0f, 1.0f);
	boarder_value[3] = clamp(1 - (diff.Max.y / BoarderSize), 0.0f, 1.0f);

	float value = 0.0f;
	float factor = 1.0f;
	vec4 col = fs_inn.Color;
	for (uint i = 0u; i < 4u; i++)
	{
		if (value < boarder_value[i])
		{
			value = boarder_value[i];
			col = boarder_col[i];
			factor = boarder_factor[i];
		}
	}
	Pixel = fs_inn.Color * factor;
	//Pixel = col;
}
