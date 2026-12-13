#include <raylib.h>
#include <vector>
#include <cmath>
#include <string>
#include <fstream>
#include <sstream>

struct point
{
	public:
	float x, y, z, u, v;
	float sx, sy, s;
};

class triangle
{
	public:
	std::vector<point> points;
	Color color;
	Texture2D t;
	triangle(const point& a, const point& b, const point& c, const Texture2D& t)
	: points{a, b, c}, color(color) ,t(t){}
};

class model
{
	public:
	std::vector<triangle> triangles;
	//model(std::vector<triangle> triangles) : triangles(triangles) {;}
	void readFile(std::ifstream& file);
};

void model::readFile(std::ifstream& file)
{
	std::string line;
	std::vector<point> points;
	std::vector<Texture2D> textures;
	std::vector<Color> colors;
	while(std::getline(file, line))
	{
		std::stringstream ss(line);
		char type;
		ss >> type;

		if(type == 'v')
		{
			point p;
			ss >> p.x >> p.y >> p.z >> p.u >> p.v;
			points.push_back(p);

		}
		else if(type == 't')
		{
			std::string textureName;
			ss >> textureName;

			Texture2D texture = LoadTexture(textureName.c_str());
			textures.push_back(texture);
		}
		else if(type == 'c')
		{
			int r, g, b;
			ss >> r >> g >> b;
			colors.push_back({r, g, b});
		}
		else if(type == 'f')
		{
			std::string vertex;
			int a, b, c, tIndex;
			char slash;

			ss >> tIndex >> a >> b >> c;

			point p1 = points[a];
			point p2 = points[b];
			point p3 = points[b];
			
			Texture2D texture;
			texture.LoadTexture(textures[t]);
			triangles.push_back({p1, p2, p3, texture, WHITE});
		}
	}
}

void rotateX(point& p, float angle)
{
	float cos_a = cos(angle);
	float sin_a = sin(angle);
	float y = (p.y * cos_a - p.z * sin_a);
	float z = (p.y * sin_a + p.z * cos_a);
	p.y = y;
	p.z = z;
}

void rotateY(point& p, float angle)
{
	float cos_a = cos(angle);
	float sin_a = sin(angle);
	float x = (p.x * cos_a - p.z * sin_a);
	float z = (p.x * sin_a + p.z * cos_a);
	p.x = x;
	p.z = z;
}
int main()
{

	const int ScreenHeight = 480;
	const int ScreenWidth = 480;
	InitWindow(ScreenWidth, ScreenHeight, "Basic 3DRenderer");
	SetTargetFPS(60);
	model room;

	room.triangles =
       	{
		// Back face
		triangle{{-1, -1, -1}, {-1,  1, -1}, { 1,  1, -1}, WHITE},
		triangle{{-1, -1, -1}, { 1,  1, -1}, { 1, -1, -1}, WHITE},

		// Front face
		triangle{{-1, -1,  1}, { 1, -1,  1}, { 1,  1,  1}, WHITE},
		triangle{{-1, -1,  1}, { 1,  1,  1}, {-1,  1,  1}, WHITE},

		// Bottom face
		triangle{{-1, -1, -1}, { 1, -1, -1}, { 1, -1,  1}, WHITE},
		triangle{{-1, -1, -1}, { 1, -1,  1}, {-1, -1,  1}, WHITE},

		// Right face
		triangle{{ 1, -1, -1}, { 1,  1, -1}, { 1,  1,  1}, WHITE},
		triangle{{ 1, -1, -1}, { 1,  1,  1}, { 1, -1,  1}, WHITE},
	
		// Top face
		triangle{{ 1,  1, -1}, {-1,  1, -1}, {-1,  1,  1}, WHITE},
		triangle{{ 1,  1, -1}, {-1,  1,  1}, { 1,  1,  1}, WHITE},

		// Left face
		triangle{{-1,  1, -1}, {-1, -1, -1}, {-1, -1,  1}, WHITE},
		triangle{{-1,  1, -1}, {-1, -1,  1}, {-1,  1,  1}, WHITE}
	};
	float px = 0, py = 0, pz = 0, pxa = 0, pya = 0, pms = 3.0f, prs = 1.5f; 
	const float NearPlane = 0.1f;
	while(!WindowShouldClose())
	{
		int maxPitch = 1.4f;
		//GetInput
		if(IsKeyDown(KEY_LEFT))
			pxa -= prs * GetFrameTime();
		if(IsKeyDown(KEY_RIGHT))
			pxa += prs * GetFrameTime();
		if(IsKeyDown(KEY_W))
		{
			px += (pms * GetFrameTime()) * sin(pxa);
			pz += (pms * GetFrameTime()) * cos(pxa);
		}
		if(IsKeyDown(KEY_S))
		{
			px -= (pms * GetFrameTime()) * sin(pxa); 
			pz -= (pms * GetFrameTime()) * cos(pxa);
		}
		if(IsKeyDown(KEY_UP) && pya < maxPitch)
			pya += prs * GetFrameTime();
		if(IsKeyDown(KEY_DOWN) && pya > -maxPitch)
			pya -= prs * GetFrameTime();
		if(pxa > (3.14 * 2)) pxa -= (3.14 * 2);
		if(pxa < -(3.14 * 2)) pxa += (3.14 * 2);
		
		std::vector<triangle> copyTriangles = room.triangles;
		//DoCalculations
		for(int i = 0; i < room.triangles.size(); ++i)
		{
			for(int j = 0; j < 3; j++)
			{
				copyTriangles[i].points[j].x -= px;
				copyTriangles[i].points[j].y -= py;
				copyTriangles[i].points[j].z -= pz;
				rotateY(copyTriangles[i].points[j], pxa);
				rotateX(copyTriangles[i].points[j], -pya);
				copyTriangles[i].points[j].sx = (ScreenWidth / 2) + (copyTriangles[i].points[j].x / copyTriangles[i].points[j].z) * 240;
				copyTriangles[i].points[j].sy = (ScreenHeight / 2) - (copyTriangles[i].points[j].y / copyTriangles[i].points[j].z) * 240;
			}
		}
		//DrawStuff
		BeginDrawing();
		ClearBackground(BLACK);
		for(int i = 0; i < room.triangles.size(); i++)
		{
				bool isVisible = true;
				for(int j = 0; j < 3; j++)
				{
					if(copyTriangles[i].points[j].z <= NearPlane)
						isVisible = false;
				}
				if(isVisible == false)
					continue;
				Vector2 pOne ={copyTriangles[i].points[0].sx, copyTriangles[i].points[0].sy};
				Vector2 pTwo ={copyTriangles[i].points[1].sx, copyTriangles[i].points[1].sy};
				Vector2 pThree ={copyTriangles[i].points[2].sx, copyTriangles[i].points[2].sy};
				DrawTriangle(pOne,pTwo,pThree,copyTriangles[i].color);
		}
		DrawText(std::to_string(pya).c_str(),10,30,20,GREEN);
		DrawText(std::to_string(pxa).c_str(),10,50,20,GREEN);
		DrawFPS(10,10);
		EndDrawing();
	}
	CloseWindow();
	return 0;
}
