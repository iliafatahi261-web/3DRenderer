#include <raylib.h>
#include <vector>
#include <cmath>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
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

struct palleteColor
{
	Color color;
	std::string name;
};

int getColorIndexInPallete(std::string color , std::vector<palleteColor> pallete)
{
	for(int i = 0; i < pallete.size(); i++)
	{
		if(color == pallete[i].name)
			return i;
	}
	return -1;
}

void model::readFile(std::ifstream& file)
{
	std::string line;
	std::vector<point> points;
	std::vector<Texture2D> textures;
	std::vector<Color> colors;
	std::vector<palleteColor> pallete;

	while(std::getline(file, line))
	{
		std::stringstream ss(line);
		char type;
		if(!(ss >> type))
			continue;
		else if(type == 'p')
		{
			std::string palleteAddress;
			ss >> palleteAddress;
			std::ifstream palleteFile(palleteAddress);
			while(std::getline(palleteFile, line))
			{
				std::stringstream ss(line);
				std::string name;
				ss >> name;
				int r, g, b, a;
				if(getColorIndexInPallete(name, pallete) != -1)
				{
					ss >> r >> g >> b >> a;
					pallete[getColorIndexInPallete(name, pallete)].color = {r, g, b, a};
				}
				else
				{
					ss >> r >> g >> b >> a;
					palleteColor currentColor = {r, g, b, a, name};
					pallete.push_back(currentColor);
				}
			}
		}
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
			Texture2D texture;
			if(textureName == "none")
				texture = {0};
			else
				texture = LoadTexture(textureName.c_str());

			textures.push_back(texture);
		}
		else if(type == 'c')
		{
			std::string c;
			ss >> c;
			Color color;
			int r, g, b, a;
			if(getColorIndexInPallete(c, pallete) != -1)
			{
				color = pallete[getColorIndexInPallete(c, pallete)].color;
			}
			else
			{
				r = std::stoi(c);
				ss >> g >> b >> a;
				color = {r, g, b, a};
			}
			colors.push_back(color);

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

	model room;
	std::ifstream file("../models/simpleCube.model");
	room.readFile(file);
	file.close();

	InitWindow(ScreenWidth, ScreenHeight, "Basic 3DRenderer");
	SetTargetFPS(60);
	float px = 0, py = 0, pz = -4, pxa = 0, pya = 0, pms = 3.0f, prs = 1.5f; 
	const float NearPlane = 0.1f;
	while(!WindowShouldClose())
	{
		int maxPitch = 1.4f;
		//GetInpu
		float wheel = GetMouseWheelMove();
		int wheelMultiplier = 3;
		if(IsKeyDown(KEY_LEFT))
			pxa -= prs * GetFrameTime();
		if(IsKeyDown(KEY_RIGHT))
			pxa += prs * GetFrameTime();
		if(IsKeyDown(KEY_W))
		{
			px += (pms * GetFrameTime()) * sin(pxa);
			pz += (pms * GetFrameTime()) * cos(pxa);
			py -= (pms * GetFrameTime()) * sin(pya);
		}
		if(IsKeyDown(KEY_S))
		{
			px -= (pms * GetFrameTime()) * sin(pxa); 
			pz -= (pms * GetFrameTime()) * cos(pxa);
			py += (pms * GetFrameTime()) * sin(pya);
		}
		if(wheel > 0)
		{
			px += (pms * GetFrameTime()) * sin(pxa) * wheelMultiplier;
			pz += (pms * GetFrameTime()) * cos(pxa) * wheelMultiplier;
			py -= (pms * GetFrameTime()) * sin(pya) * wheelMultiplier;
		}
		if(wheel < 0)
		{
			px -= (pms * GetFrameTime()) * sin(pxa) * wheelMultiplier; 
			pz -= (pms * GetFrameTime()) * cos(pxa) * wheelMultiplier;
			py += (pms * GetFrameTime()) * sin(pya) * wheelMultiplier;
		}
		if(IsKeyDown(KEY_A))
		{
			px -= (pms * GetFrameTime()) * cos(pxa);
			pz += (pms * GetFrameTime()) * sin(pxa);
		}
		if(IsKeyDown(KEY_D))
		{
			px += (pms * GetFrameTime()) * cos(pxa);
			pz -= (pms * GetFrameTime()) * sin(pxa);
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
		
		model copyModel;
		copyModel.triangles = room.triangles;
		//DoCalculations
		for(int i = 0; i < room.triangles.size(); ++i)
		{
			for(int j = 0; j < 3; j++)
			{
				copyModel.triangles[i].points[j].x -= px;
				copyModel.triangles[i].points[j].y -= py;
				copyModel.triangles[i].points[j].z -= pz;
				rotateY(copyModel.triangles[i].points[j], pxa);
				rotateX(copyModel.triangles[i].points[j], pya);
				copyModel.triangles[i].points[j].sx = (ScreenWidth / 2) + (copyModel.triangles[i].points[j].x / copyModel.triangles[i].points[j].z) *  ScreenWidth/2;
				copyModel.triangles[i].points[j].sy = (ScreenHeight / 2) - (copyModel.triangles[i].points[j].y / copyModel.triangles[i].points[j].z) * ScreenHeight/2;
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
					if(copyModel.triangles[i].points[j].z <= NearPlane)
						isVisible = false;
				}
				if(isVisible == false)
					continue;
				Vector2 pOne = {copyModel.triangles[i].points[0].sx, copyModel.triangles[i].points[0].sy};
				Vector2 pTwo = {copyModel.triangles[i].points[1].sx, copyModel.triangles[i].points[1].sy};
				Vector2 pThree = {copyModel.triangles[i].points[2].sx, copyModel.triangles[i].points[2].sy};
				DrawTriangle(pOne, pTwo, pThree, copyModel.triangles[i].color);

		}
		DrawText(std::to_string(pya).c_str(),10,30,20,GREEN);
		DrawText(std::to_string(pxa).c_str(),10,50,20,GREEN);
		DrawFPS(10,10);
		EndDrawing();
	}
}
