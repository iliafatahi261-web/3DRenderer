#include <raylib.h>
#include <vector>
#include <cmath>
#include <string>

struct point
{
	public:
	float x, y, z;
	int sx, sy, s;
};

class triangle
{
	public:
	std::vector<point> points;
	Color color;
	triangle(point a, point b, point c, Color color)
	: points{a, b, c}, color(color){}
};

void rotateY(point& p, float angle)
{
	float cos_a = cos(angle);
	float sin_a = sin(angle);
	float x = (p.x * cos_a - p.z * sin_a);
	float z = (p.x * sin_a + p.z * cos_a);
	p.x = x;
	p.z = z;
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

bool clipLine(point& a , point& b, float nearPlane)
{
	bool aBehind = a.z < nearPlane;
	bool bBehind = b.z < nearPlane;

	if(aBehind && bBehind)
		return false;
	if(aBehind || bBehind)
	{
		float t = (nearPlane - a.z) / (b.z - a.z);

		point inter;

		inter.x = a.x + t * (b.x - a.x);
		inter.y = a.y + t * (b.y - a.y);
		inter.z = nearPlane;

		if(aBehind)
			a = inter;
		else 
			b = inter;
	}
	return true;
}

class model
{
	public:
	std::vector<triangle> triangles;
	model(std::vector<triangle> triangles) : triangles(triangles) {;}
};

model room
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
});

int main()
{

	const int ScreenHeight = 480;
	const int ScreenWidth = 480;
	InitWindow(ScreenWidth, ScreenHeight, "Basic 3DRenderer");
	SetTargetFPS(60);

	float px = 0, py = 0, pz = 0, pa = 0, pms = 3.0f, prs = 1.5f; //player speed
	float pitch = 0;
	//const float nearPlane = 0.1f;
	while(!WindowShouldClose())
	{
		int maxPitch = 1.4f;
		//GetInput
		if(IsKeyDown(KEY_LEFT))
			pa -= prs * GetFrameTime();
		if(IsKeyDown(KEY_RIGHT))
			pa += prs * GetFrameTime();
		if(IsKeyDown(KEY_W))
		{
			px += (pms * GetFrameTime()) * sin(pa);
			pz += (pms * GetFrameTime()) * cos(pa);
		}
		if(IsKeyDown(KEY_S))
		{
			px -= (pms * GetFrameTime()) * sin(pa); 
			pz -= (pms * GetFrameTime()) * cos(pa);
		}
		if(IsKeyDown(KEY_UP) && pitch < maxPitch)
			pitch += prs * GetFrameTime();
		if(IsKeyDown(KEY_DOWN) && pitch > -maxPitch)
			pitch -= prs * GetFrameTime();
		if(pa > (3.14 * 2)) pa -= (3.14 * 2);
		if(pa < -(3.14 * 2)) pa += (3.14 * 2);
		
		std::vector<triangle> copyTriangles = room.triangles;
		//DoCalculations
		for(int i = 0; i < room.triangles.size(); ++i)
		{
			for(int j = 0; j < 3; j++)
			{
				copyTriangles[i].points[j].x -= px;
				copyTriangles[i].points[j].y -= py;
				copyTriangles[i].points[j].z -= pz;
				rotateY(copyTriangles[i].points[j], pa);
				rotateX(copyTriangles[i].points[j], -pitch);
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
					if(copyTriangles[i].points[j].z <= 0.1f)
						isVisible = false;
				}
				if(isVisible == false)
					continue;
				Vector2 pOne ={copyTriangles[i].points[0].sx, copyTriangles[i].points[0].sy};
				Vector2 pTwo ={copyTriangles[i].points[1].sx, copyTriangles[i].points[1].sy};
				Vector2 pThree ={copyTriangles[i].points[2].sx, copyTriangles[i].points[2].sy};
				DrawTriangle(pOne,pTwo,pThree,copyTriangles[i].color);
		}
		DrawText(std::to_string(pitch).c_str(),10,30,20,GREEN);
		DrawText(std::to_string(pa).c_str(),10,50,20,GREEN);
		DrawFPS(10,10);
		EndDrawing();
	}
	CloseWindow();
	return 0;
}
