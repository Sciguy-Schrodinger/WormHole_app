#include "raylib.h"
#include <iostream>
#include <cmath>

using namespace std;

int width = 1000;
int height = 1000;
int spacing = 20;

float center_mass_radius = 1;
float center_mass = 15000;

float x_cm = (float)width/2.0 + spacing;
float y_cm = (float)height/2.0 + spacing;

float z_min = 70;
float z_max = 120;
float delta_z = z_min;

int direction = 1;

void flat_space_time_3d(float delta_z){
  for(int x = -width/2.0; x < width/2.0; x += spacing){
    for(int y = -height/2.0; y < height/2.0; y+= spacing){
      Vector3 space = {x + x_cm,y + y_cm,delta_z};
      DrawSphere(space, 1.5, WHITE);
      
    }
  }
}

void warped_spacetime_3D(float delta_z){
  float step_angle = 10.0f * DEG2RAD;  
    float step_z = 1.0f;               
    float max_z = 80.0f;
    
    for (float dz = 1.0f; dz < max_z; dz += step_z){
        float radius = 50.0f / dz;  
	
        for (float angle = 0; angle < 2*PI; angle += step_angle){
            float x = radius * cosf(angle);
            float y = radius * sinf(angle);

            Vector3 pos_down = {x + x_cm, y + y_cm, -dz + delta_z}; 
	    Vector3 pos_up = {x + x_cm, y + y_cm, dz - delta_z};
	    
	    DrawSphere(pos_down, 1.5, WHITE);
	    DrawSphere(pos_up, 1.5, WHITE);
        }
    }
}


int main(){
  InitWindow(1000, 1000, "WormHole");
  SetTargetFPS(60);
  
  float angle = 0.0f;
  float radius = 900.0f;
  float height = 100.0f;  // height above the center

  Camera3D camera = {0};
  camera.position = (Vector3){x_cm,y_cm,0.0f};
  camera.target = (Vector3){x_cm,y_cm,-100.0f};
  camera.up = (Vector3){0.0f,0.0f,1.0f};
  camera.fovy = 45.0f;
  camera.projection = CAMERA_PERSPECTIVE;
    
  while(!WindowShouldClose()){
    BeginDrawing();
    ClearBackground(BLACK);

    Vector3 rotation = {0};
    
    if(IsKeyDown(KEY_LEFT)){
      angle -= 0.01f;
    }
    
    if(IsKeyDown(KEY_RIGHT)){
      angle += 0.01f;
    }
    
    if(IsKeyDown(KEY_UP)){
      radius -= 5.0f;
    }
    
    if(IsKeyDown(KEY_DOWN)){
      radius += 5.0f;
    }
    
    // Update camera position to orbit around center mass
    camera.position.x = x_cm + radius * cosf(angle);
    camera.position.y = y_cm + radius * sinf(angle);
    camera.position.z = height/2.0;

    camera.target = (Vector3){x_cm, y_cm, 0.0f};     // always look at the center
    camera.up = (Vector3){0.0f, 0.0f, 1.0f};         // Z is up
    
    BeginMode3D(camera);

    delta_z += direction;

    if(delta_z >= z_max || delta_z <= z_min){
      direction *= -1;
    }
    
    warped_spacetime_3D(delta_z);
    flat_space_time_3d(delta_z);
    flat_space_time_3d(-delta_z);
    
    EndMode3D();		
    EndDrawing();
  }
	
CloseWindow();
  return 0;
}
