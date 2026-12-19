#include <SDL.h>            

#include "simple_json.h"
#include "simple_logger.h"

#include "gfc_input.h"
#include "gfc_config_def.h"
#include "gfc_vector.h"
#include "gfc_matrix.h"
#include "gfc_audio.h"
#include "gfc_string.h"
#include "gfc_actions.h"

#include "gf2d_sprite.h"
#include "gf2d_font.h"
#include "gf2d_actor.h"
#include "gf2d_mouse.h"

#include "gf3d_vgraphics.h"
#include "gf3d_pipeline.h"
#include "gf3d_swapchain.h"

#include "model.h"
#include "gf3d_mesh.h"

#include "window.h"

#include "entity.h"
#include "element.h"
#include "player.h"
#include "collider.h"

#include "enemy.h"
#include "rpg_battler.h"

#include "puzzle.h"

#include "particle.h"

#include "audio.h"
#include "level.h"

extern int __DEBUG;

static int _done = 0;
static Uint32 frame_delay = 33;
static float fps = 0;

void parse_arguments(int argc,char *argv[]);
void game_frame_delay();

static int player_die = 0;

void exitGame()
{
    _done = 1;
}


void game_start_level() {

    int load = 1;
    





    
    //test enemy

    if (load == 1)
    {
        level_load("maps/saved_level.json");
    }
    else
    {
        make_platform(
            gfc_vector3d(0, 0, -1),
            gfc_vector3d(40, 40, 1)
        );

        make_platform(
            gfc_vector3d(70, 5, -1),
            gfc_vector3d(20, 20, 1)
        );
        player_spawn(gfc_vector3d(0, 0, 5));
        Entity* test_enemy = enemy_entity_new(gfc_vector3d(5, 5, 1));


        enemy_entity_new(gfc_vector3d(10, 20, 1));

        enemy_entity_new(gfc_vector3d(-20, -20, 1));

        enemy_entity_new(gfc_vector3d(90, -30, 1));
        enemy_entity_new(gfc_vector3d(100, 40, 1));

        Entity* door = wood_door_entity_new(gfc_vector3d(-5, -3, 4));
        wood_door_entity_new(gfc_vector3d(-11, -3, 4));

        grate_door_entity_new(gfc_vector3d(6, -3, 4));
    }
    
    
}
void game_run_level()
{
    GFC_Matrix4 mat;
    GFC_Matrix4* view;
    view = gf3d_vgraphics_get_view_matrix();
    GFC_Vector3D offset = { 0,-15,0 };
    Entity* player = get_player();
    GFC_Vector3D cam_pos;
    GFC_Vector3D cam_target = gfc_vector3d(0, 0, 0);
    if (rpg_battle_get_active())
    {
        cam_target = gfc_vector3d(player->position.x + 2, player->position.y + 2, player->position.z);
        gfc_vector3d_add(cam_pos, player->position, gfc_vector3d(0, -7, 3));
    }
    else
    {
        cam_target = player->position;
        gfc_vector3d_add(cam_pos, player->position, gfc_vector3d(0, -20, 10));
    }

    gfc_matrix4_view(*view, cam_pos, cam_target, gfc_vector3d(0, 0, 1));
    //slog("at window stuff");
    window_manager_think_all();
    //slog("after window think");
    window_manager_update_all();
    //slog("after window update");
    window_manager_draw_all();
    //slog("after window draw");
    collider_manager_check_collisions();
    entity_system_think();
    entity_system_update();
    entity_system_postupdate();
    entity_system_draw();

    particle_system_think();
    particle_system_update();
    particle_system_draw();

    if (rpg_battle_get_active())
    {
        rpg_battle_think();
        rpg_battle_update();
        rpg_battle_draw();
        RPG_Battler* battler = (RPG_Battler*)player->rpg_battler;
        if (battler->hp <= 0)
        {
            player_die = 1;
            rpg_battle_set_active(0);
        }
        
    }


    //gf2d_font_draw_line_tag("ALT+F4 to exit",FT_H1,GFC_COLOR_WHITE, gfc_vector2d(10,10));



    //gf2d_font_draw_line_tag("SO COOL", FT_H1, GFC_COLOR_WHITE, gfc_vector2d(10, 200));
}

void game_edit_level() {
    GFC_Matrix4 mat;
    GFC_Matrix4* view;
    view = gf3d_vgraphics_get_view_matrix();
    GFC_Vector3D offset = { 0,-15,0 };
    Entity* player = get_player();
    GFC_Vector3D cam_pos;
    GFC_Vector3D cam_target = gfc_vector3d(0, 0, 0);
    cam_target = player->position;
    gfc_vector3d_add(cam_pos, player->position, gfc_vector3d(0, -20, 10));

    gfc_matrix4_view(*view, cam_pos, cam_target, gfc_vector3d(0, 0, 1));
    //slog("at window stuff");
    window_manager_think_all();
    //slog("after window think");
    window_manager_update_all();
    //slog("after window update");
    window_manager_draw_all();
    //slog("after window draw");
    //collider_manager_check_collisions();

    entity_system_postupdate();
    entity_system_draw();

    //player/cursor movement
    GFC_Vector3D move = { 0 };
    if (gfc_input_command_down("item_up"))
    {
        //slog("moving up");
        move.y = 1;
    }
    if (gfc_input_command_down("item_down"))
    {
        move.y = -1;
    }
    if (gfc_input_command_down("item_left"))
    {
        move.x = -1;
    }
    if (gfc_input_command_down("item_right"))
    {
        move.x = 1;
    }
    if (gfc_input_command_down("item_rise"))
    {
        move.z = 1;
    }
    if (gfc_input_command_down("item_descend"))
    {
        move.z = -1;
    }

    if ((move.x != 0) || (move.y != 0) || (move.z != 0))
    {
        //slog("setting velocity");
        gfc_vector3d_normalize(&move);
        gfc_vector3d_scale(move, move, 0.3);
        player->position.x += move.x;
        player->position.y += move.y;
        player->position.z += move.z;
        //ROTATION
        if ((move.x != 0) || (move.y != 0))
        {

            player->rotation.z = atan2(move.x, -move.y);
        }
    }

    particle_system_think();
    particle_system_update();
    particle_system_draw();


    //place objects
    if (gfc_input_command_pressed("battle_1"))
    {
        make_small_platform(player->position);
    }
    else if (gfc_input_command_pressed("battle_2"))
    {
        make_big_platform(player->position);
    }
    else if (gfc_input_command_pressed("battle_3"))
    {
        enemy_entity_new(player->position);
    }
    else if (gfc_input_command_pressed("battle_4"))
    {
        wood_door_entity_new(player->position);
    }
    else if (gfc_input_command_pressed("battle_5"))
    {
        grate_door_entity_new(player->position);
    }
    else if (gfc_input_command_pressed("battle_6"))
    {
        awesome_purple_agumon_entity_new(player->position);
    }
    else if (gfc_input_command_pressed("no"))
    {
        Collider* playerCol = (Collider*)player->collider;
        GFC_Box myBox = box_reposition(playerCol->box, player->position);
        Collider* otherCollider = get_first_collider_at_area(myBox);
        if (otherCollider != NULL)
        {
            entity_free(otherCollider->entity);
        }
    }
    

    //gf2d_font_draw_line_tag("ALT+F4 to exit",FT_H1,GFC_COLOR_WHITE, gfc_vector2d(10,10));

    //save level
    if (gfc_input_command_pressed("test_level_save"))
    {
        //	slog("saving level1");
        level_save();
    }

    //gf2d_font_draw_line_tag("SO COOL", FT_H1, GFC_COLOR_WHITE, gfc_vector2d(10, 200));
}

int main(int argc,char *argv[])
{
    //local variables
    Sprite *bg;
    Model* agumon;
    Entity* agumon_ent;

    GFC_Matrix4 mat;
    GFC_Matrix4* view;
    GFC_Vector3D offset = { 0,-15,0 };

    int editing = 0;
    int main_menu = 1;
    //initializtion    
    parse_arguments(argc,argv);
    init_logger("gf3d.log",0);
    slog("gf3d begin");
    //gfc init
    gfc_input_init("config/input.cfg");
    gfc_config_def_init();
    gfc_action_init(1024);
    slog("gfc initiated");
    //gf3d init

    gf3d_vgraphics_init("config/setup.cfg");
    slog("vgraphics initiated");
    
    //particle_system_init(256);

    gf2d_font_init("config/font.cfg");
    slog("font initiated");
    gf2d_actor_init(1000);
    slog("actor initiated");

    collider_manager_init(1024);

    rpg_battle_manager_init();
    slog("gf3d initiated");
    //init audio here too please
    
    //game init

    gfc_matrix4_identity(mat);
    
    slog("got gf3d matrix");

    srand(SDL_GetTicks());
    slog_sync();
    bg = gf2d_sprite_load_image("images/bg_flat.png");
    gf2d_mouse_load("actors/mouse.actor");
    window_manager_init(128);

    


    //commented out because it takes forever to load
    //Entity* awesome_purple_agumon = awesome_purple_agumon_entity_new(gfc_vector3d(70, 10, 1));



    /*
    Entity* test_ground_ent2 = entity_new();
    test_ground_ent2->position = gfc_vector3d(-1, -1, 1);
    test_ground_ent2->solid = 1;
    test_ground_ent2->model = model_load("models/cube.model");
    GFC_Box ground_box2 = gfc_box(0, 0, 0, 2, 2, 2);
    Collider* ground_collider2 = collider_new(ground_box2, false, test_ground_ent2);
    test_ground_ent2->collider = ground_collider2;
    test_ground_ent2->scale = gfc_vector3d(2, 2, 2);
    */
    

    /////PARTICLES TIME

    //////PARTICLES OVER

    
    slog("making a new awesome window");
    //Window *window = window_new();
    //Element* window_text = text_new(window, gfc_vector2d(0, 0), gfc_vector2d(500, 300), "text");
    audio_init();
    audio_music_play("audio/shop.mp3");

    

    

    slog("game loop about to start");
    
    // main game loop    
    while(!_done)
    {
        
        //slog("we are in game loop");
        gfc_input_update();
        gf2d_mouse_update();
        //slog("just before font update...?");
        gf2d_font_update();
        //camera updaes
        //slog("right before graphics render start");
        gf3d_vgraphics_render_start();
        if (main_menu == 1)
        {
            char buffer[64];
            sprintf(buffer, "PRESS Z TO PLAY THE VIDEO GAME");
            gf2d_font_draw_line_tag(buffer, FT_H1, GFC_COLOR_MAGENTA, gfc_vector2d(50, 50));
            
        }
        else
        {
            if (gfc_input_command_pressed("edit"))
            {
                if (editing == 0)
                {
                    editing = 1;
                    audio_music_play("audio/local_forecast.mp3");
                }
                else
                {
                    editing = 0;
                    audio_music_play("audio/shademan.mp3");
                }
            }

            if (editing == 0)
            {
                game_run_level();
            }
            else
            {
                game_edit_level();
            }
        
        }
        
                
        gf3d_vgraphics_render_end();
        if ((gfc_input_command_pressed("cancel") || player_die > 0) && (main_menu == 0))
        {
            entity_close();
            main_menu = 1;
            player_die = 0;
            audio_music_play("audio/shop.mp3");
        }
        if (gfc_input_command_pressed("action") && (main_menu == 1)) {
            main_menu = 0;
            entity_init(256);
            audio_music_play("audio/shademan.mp3");
            game_start_level();
            
        }

        gf2d_mouse_draw();
        if (gfc_input_command_down("exit"))_done = 1; // exit condition
        game_frame_delay();
    }    
    vkDeviceWaitIdle(gf3d_vgraphics_get_default_logical_device());    
    //cleanup
    slog("gf3d program end");
    exit(0);
    slog_sync();
    return 0;
}

void parse_arguments(int argc,char *argv[])
{
    int a;

    for (a = 1; a < argc;a++)
    {
        if (strcmp(argv[a],"--debug") == 0)
        {
            __DEBUG = 1;
        }
    }    
}

void game_frame_delay()
{
    Uint32 diff;
    static Uint32 now;
    static Uint32 then;
    then = now;
    slog_sync();// make sure logs get written when we have time to write it
    now = SDL_GetTicks();
    diff = (now - then);
    if (diff < frame_delay)
    {
        SDL_Delay(frame_delay - diff);
    }
    fps = 1000.0/MAX(SDL_GetTicks() - then,0.001);
//     slog("fps: %f",fps);
}
/*eol@eof*/
