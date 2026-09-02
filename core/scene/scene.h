//
// Created by xinitrix on 01.09.2026.
//

#ifndef MINIMALENGINE_SCENE_H
#define MINIMALENGINE_SCENE_H

typedef struct scene_t {
    int (*start)(void);
    int (*update)(void);
    int (*stop)(void);
} scene_t;


#endif //MINIMALENGINE_SCENE_H
