#include<stdio.h>
#include<string.h>
#include <stdbool.h>

typedef struct SystemState
{
    bool LED;
    char* MODE;
} SystemState;

typedef enum 
{
    EVENT_NONE = 0,
    EVENT_SHORT,
    EVENT_LONG,
    EVENT_DOUBLE
} EventType;

#define QUEUE_Size 4

typedef struct 
{
    EventType buffer[QUEUE_Size];
    int head;
    int tail;
    int count;
}EventQueue;

void queue_init(EventQueue *queue)
{
    queue->head = 0;
    queue->tail = 0;
    queue->count = 0;
}

bool queue_is_full(EventQueue *queue)
{
    return queue->count == QUEUE_Size;
}

bool queue_is_empty(EventQueue *queue)
{
    return queue->count == 0;
}

bool queue_push(EventQueue *queue, EventType event)
{
    if (queue_is_full(queue)) return false;
    
    queue->buffer[queue->tail] = event;
    queue->tail = (queue->tail + 1) % QUEUE_Size;
    queue->count++;

    return true;
}

bool queue_pop(EventQueue *queue, EventType *event)
{
    if(queue_is_empty(queue))  return false;

    *event = queue->buffer[queue->head];
    queue->head = (queue->head + 1) % QUEUE_Size;
    queue->count--;

    return true; 
}

const char* event_to_string(EventType event)
{
    switch (event) {
    case EVENT_SHORT:
        return "short";
    case EVENT_LONG:
        return "long";
    case EVENT_DOUBLE:
        return "double";
    default:
        return "none";
    }
}

void handle_event(SystemState *state, EventType event)
{
    printf("handle event: %s\n", event_to_string(event));

    switch (event) {
    case EVENT_SHORT:
        state->LED = !state->LED;
        printf("LED toggled\n");
        break;

    case EVENT_LONG:
        state->MODE = "config";
        printf("enter config mode\n");
        break;

    case EVENT_DOUBLE:
        printf("factory reset warning\n");
        break;

    default:
        break;
    }
}

EventType parse_event_command(char *cmd)
{
    if (strcmp(cmd, "short") == 0) {
        return EVENT_SHORT;
    } else if (strcmp(cmd, "long") == 0) {
        return EVENT_LONG;
    } else if (strcmp(cmd, "double") == 0) {
        return EVENT_DOUBLE;
    }

    return EVENT_NONE;
}

void print_status(SystemState* state, EventQueue *queue)
{
    printf("LED: %s\nMODE: %s\n",state->LED ? "ON" : "OFF", state->MODE);
    printf("QUEUE: %d\n", queue->count);
}

bool handle_command(SystemState *state, EventQueue *queue, char *cmd)
{
    EventType event = parse_event_command(cmd);

    if(event != EVENT_NONE)
    {
        if(queue_push(queue, event)) printf("event queued: %s\n",event_to_string(event));
        else printf("queue full\n");
        return true;
    }
    if(strcmp(cmd,"process") == 0)
    {
        EventType out_event;
        if(queue_pop(queue, &out_event)) handle_event(state, out_event);
        else printf("queue empty\n");
        return true;
    }
    if (strcmp(cmd, "process_all") == 0) {
        EventType out_event;

        while (queue_pop(queue, &out_event)) {
            handle_event(state, out_event);
        }

        return true;
    }
    if (strcmp(cmd, "status") == 0) {
        print_status(state, queue);
        return true;
    }

    if (strcmp(cmd, "exit") == 0) {
        printf("bye\n");
        return false;
    }

    printf("unknown command\n");
    return true;
}

int main()
{
    SystemState sys_state={
    .LED=false,
    .MODE="normal"
    };
    EventQueue queue;
    queue_init(&queue);
    char cmd[32];
    while (1)
    {
        scanf("%31s",cmd);
        if(!handle_command(&sys_state, &queue, cmd)) return 0;
    }
    return 0;
}