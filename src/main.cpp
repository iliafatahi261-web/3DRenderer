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
	Texture2D texture;
	triangle(const point a, const point b, const point c, const Texture2D texture, const Color color)
	: points{a, b, c}, color(color) ,texture(texture){}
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
		if(!(ss >> type))
			continue;
		else if(type == 'v')
		{
			point p;
			ss >> p.x >> p.y >> p.z >> p.u >> p.v;
			points.push_back(p);

		}
		else if(type == 't')
		{
			std::string textureName;
			ss >> textureName;
			
			if(textureName == "none")
			{
				Texture2D texture = {0};
				textures.push_back(texture);
			}
			else
			{
				Texture2D texture = LoadTexture(textureName.c_str());
				textures.push_back(texture);
			}
		}
		else if(type == 'c')
		{
			std::string c;
			ss >> c;
			int r, g, b;
			if (c == "WHITE")
			{
				r = g = b = 255;
			}
			else if(c == "GREEN")
			{
				r = b = 0;
				g = 255;
			}
			else if(c == "BLUE")
			{
				r = g = 0;
				b = 255;
			}
			else if(c == "RED")
			{
				r = 255;
				g = b = 0;
			}
			else if(c == "BLACK")
			{
				r = g = b = 0;
			}
			else if(c == "TEAL")
			{
				r = 0;
				g = b = 192;
			}
			else
			{
				r = std::stoi(c);
				ss >> g >> b;
			}
			colors.push_back({
						(unsigned char)r,
				       		(unsigned char)g,
					       	(unsigned char)b,
						255});

		}
		else if(type == 'f')
		{
			std::string vertex;
			int a, b, c, tIndex;
			char slash;
			int cIndex;

			ss >> tIndex >> cIndex >> a >> b >> c;

			point p1 = points[a];
			point p2 = points[b];
			point p3 = points[c];
			
			Color color;
			triangles.push_back({p1, p2, p3, textures[tIndex], colors[cIndex]});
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
	std::ifstream file("../models/simpleCube.model");
	room.readFile(file);
	file.close();

	float px = 0, py = 0, pz = -4, pxa = 0, pya = 0, pms = 3.0f, prs = 1.5f; 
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
		if(IsKeyDown(KEY_E))
		{
			py += pms * GetFrameTime();

		}
		if(IsKeyDown(KEY_Q))
		{
			py -= pms * GetFrameTime();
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
				copyTriangles[i].points[j].sx = (ScreenWidth / 2) + (copyTriangles[i].points[j].x / copyTriangles[i].points[j].z) *  ScreenWidth/2;
				copyTriangles[i].points[j].sy = (ScreenHeight / 2) - (copyTriangles[i].points[j].y / copyTriangles[i].points[j].z) * ScreenHeight/2;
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
				Vector2 pOne = {copyTriangles[i].points[0].sx, copyTriangles[i].points[0].sy};
				Vector2 pTwo = {copyTriangles[i].points[1].sx, copyTriangles[i].points[1].sy};
				Vector2 pThree = {copyTriangles[i].points[2].sx, copyTriangles[i].points[2].sy};
				DrawTriangle(pOne, pTwo, pThree, room.triangles[i].color);

		}
		DrawText(std::to_string(pya).c_str(),10,30,20,GREEN);
		DrawText(std::to_string(pxa).c_str(),10,50,20,GREEN);
		DrawFPS(10,10);
		EndDrawing();
	}
	CloseWindow();
	return 0;
}
