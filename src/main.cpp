#include <raylib.h>
#include <vector>
#include <cmath>
#include <string>
#include <fstream>
#include <sstream>

struct point
{
	public:
	float x, y, z;
	float sx, sy, s;
};

class triangle
{
	public:
	std::vector<point> points;
	Color color;
	triangle(point a, point b, point c, Color color)
	: points{a, b, c}, color(color){}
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
	
	while(std::getline(file, line))
	{
		std::stringstream ss(line);
		char type;
		ss >> type;

		if(type == 'v')
		{
			point p;
			ss >> p.x >> p.y >> p.z;
			points.push_back(p);

		}
		if(type == 'f')
		{
			int a, b, c;
			ss >> a >> b >> c;
			triangles.push_back
			(
			triangle{
			points[a - 1],
			points[b - 1],
			points[c - 1],
			WHITE}
			);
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

/*model room
({
    // Wall 0
    triangle({0.000f,-2.5f,5.000f}, {1.767f,-2.5f,4.267f}, {1.767f,2.5f,4.267f}, WHITE),
    triangle({0.000f,-2.5f,5.000f}, {1.767f,2.5f,4.267f}, {0.000f,2.5f,5.000f}, WHITE),
    triangle({1.767f,-2.5f,4.267f}, {3.535f,-2.5f,3.535f}, {3.535f,2.5f,3.535f}, WHITE),
    triangle({1.767f,-2.5f,4.267f}, {3.535f,2.5f,3.535f}, {1.767f,2.5f,4.267f}, WHITE),

    // Wall 1
    triangle({3.535f,-2.5f,3.535f}, {4.267f,-2.5f,1.767f}, {4.267f,2.5f,1.767f}, WHITE),
    triangle({3.535f,-2.5f,3.535f}, {4.267f,2.5f,1.767f}, {3.535f,2.5f,3.535f}, WHITE),
    triangle({4.267f,-2.5f,1.767f}, {5.000f,-2.5f,0.000f}, {5.000f,2.5f,0.000f}, WHITE),
    triangle({4.267f,-2.5f,1.767f}, {5.000f,2.5f,0.000f}, {4.267f,2.5f,1.767f}, WHITE),

    // Wall 2
    triangle({5.000f,-2.5f,0.000f}, {4.267f,-2.5f,-1.767f}, {4.267f,2.5f,-1.767f}, WHITE),
    triangle({5.000f,-2.5f,0.000f}, {4.267f,2.5f,-1.767f}, {5.000f,2.5f,0.000f}, WHITE),
    triangle({4.267f,-2.5f,-1.767f}, {3.535f,-2.5f,-3.535f}, {3.535f,2.5f,-3.535f}, WHITE),
    triangle({4.267f,-2.5f,-1.767f}, {3.535f,2.5f,-3.535f}, {4.267f,2.5f,-1.767f}, WHITE),

    // Wall 3
    triangle({3.535f,-2.5f,-3.535f}, {1.767f,-2.5f,-4.267f}, {1.767f,2.5f,-4.267f}, WHITE),
    triangle({3.535f,-2.5f,-3.535f}, {1.767f,2.5f,-4.267f}, {3.535f,2.5f,-3.535f}, WHITE),
    triangle({1.767f,-2.5f,-4.267f}, {0.000f,-2.5f,-5.000f}, {0.000f,2.5f,-5.000f}, WHITE),
    triangle({1.767f,-2.5f,-4.267f}, {0.000f,2.5f,-5.000f}, {1.767f,2.5f,-4.267f}, WHITE),

    // Wall 4
    triangle({0.000f,-2.5f,-5.000f}, {-1.767f,-2.5f,-4.267f}, {-1.767f,2.5f,-4.267f}, WHITE),
    triangle({0.000f,-2.5f,-5.000f}, {-1.767f,2.5f,-4.267f}, {0.000f,2.5f,-5.000f}, WHITE),
    triangle({-1.767f,-2.5f,-4.267f}, {-3.535f,-2.5f,-3.535f}, {-3.535f,2.5f,-3.535f}, WHITE),
    triangle({-1.767f,-2.5f,-4.267f}, {-3.535f,2.5f,-3.535f}, {-1.767f,2.5f,-4.267f}, WHITE),

    // Wall 5
    triangle({-3.535f,-2.5f,-3.535f}, {-4.267f,-2.5f,-1.767f}, {-4.267f,2.5f,-1.767f}, WHITE),
    triangle({-3.535f,-2.5f,-3.535f}, {-4.267f,2.5f,-1.767f}, {-3.535f,2.5f,-3.535f}, WHITE),
    triangle({-4.267f,-2.5f,-1.767f}, {-5.000f,-2.5f,0.000f}, {-5.000f,2.5f,0.000f}, WHITE),
    triangle({-4.267f,-2.5f,-1.767f}, {-5.000f,2.5f,0.000f}, {-4.267f,2.5f,-1.767f}, WHITE),

    // Wall 6
    triangle({-5.000f,-2.5f,0.000f}, {-4.267f,-2.5f,1.767f}, {-4.267f,2.5f,1.767f}, YELLOW),
    triangle({-5.000f,-2.5f,0.000f}, {-4.267f,2.5f,1.767f}, {-5.000f,2.5f,0.000f}, BLUE),
    triangle({-4.267f,-2.5f,1.767f}, {-3.535f,-2.5f,3.535f}, {-3.535f,2.5f,3.535f}, BLUE),
    triangle({-4.267f,-2.5f,1.767f}, {-3.535f,2.5f,3.535f}, {-4.267f,2.5f,1.767f}, YELLOW),

    // Wall 7
    triangle({-3.535f,-2.5f,3.535f}, {-1.767f,-2.5f,4.267f}, {-1.767f,2.5f,4.267f}, WHITE),
    triangle({-3.535f,-2.5f,3.535f}, {-1.767f,2.5f,4.267f}, {-3.535f,2.5f,3.535f}, WHITE),
    triangle({-1.767f,-2.5f,4.267f}, {0.000f,-2.5f,5.000f}, {0.000f,2.5f,5.000f}, WHITE),
    triangle({-1.767f,-2.5f,4.267f}, {0.000f,2.5f,5.000f}, {-1.767f,2.5f,4.267f}, WHITE),
});*/

int main()
{

	const int ScreenHeight = 480;
	const int ScreenWidth = 480;
	InitWindow(ScreenWidth, ScreenHeight, "Basic 3DRenderer");
	SetTargetFPS(60);

	float px = 0, py = 0, pz = 0, pxa = 0, pya = 0, pms = 3.0f, prs = 1.5f; 
	const float NearPlane = 0.1f;
	model room;
	std::ifstream file;
	file.open("../models/simpleCube.obj");
	room.readFile(file);
	file.close();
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
