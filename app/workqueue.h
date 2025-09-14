#ifndef _APP_WORKQUEUE_H
#define _APP_WORKQUEUE_H

typedef void (*work_t)(void *parameter);

void workqueue_init(void);
void workqueue_run(work_t, void *parameter);

#endif // ! _APP_WORKQUEUE_H
