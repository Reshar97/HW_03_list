#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/list.h>
#include <linux/slab.h>
#include <linux/string.h>

#define NUM_TASKS 5

/* Структура для хранения задачи */
struct task_entry {
    int id;
    char name[32];
    int priority;
    struct list_head list;
};

static LIST_HEAD(task_list); // Голова списка

/* Функция сравнения приоритетов для сортировки */
static int compare_priority(const struct task_entry *a, const struct task_entry *b) {
    return a->priority > b->priority;
}

/* Вставка задачи в отсортированный список */
static void insert_task_sorted(struct task_entry *new_task) {
    struct task_entry *pos;
    list_for_each_entry(pos, &task_list, list) {
        if (compare_priority(new_task, pos)) {
            list_add_tail(&new_task->list, &pos->list);
            return;
        }
    }
    list_add_tail(&new_task->list, &task_list);
}

/* Инициализация модуля */
static int __init ex_list_init(void) {
    int i;
    struct task_entry *task;
    const char *names[NUM_TASKS] = {"TaskA", "TaskB", "TaskC", "TaskD", "TaskE"};
    int priorities[NUM_TASKS] = {3, 1, 5, 2, 4};

    printk(KERN_INFO "ex_list: Модуль Загружен. Создан список задач.\n");

    for (i = 0; i < NUM_TASKS; i++) {
        task = kmalloc(sizeof(*task), GFP_KERNEL);
        if (!task) {
            printk(KERN_ERR "ex_list: Не удалось выделить память для задачи. %d\n", i);
            return -ENOMEM;
        }
        task->id = i + 1;
        strncpy(task->name, names[i], sizeof(task->name));
        task->priority = priorities[i];

        printk(KERN_INFO "ex_list: Добавлена задача %d: '%s', приоритет %d\n", task->id, task->name, task->priority);
        insert_task_sorted(task);
    }

    printk(KERN_INFO "ex_list: Проверка порядка в списке после сортировки:");
    
    struct task_entry *task_iter; 
    list_for_each_entry(task_iter, &task_list, list) {
        printk(KERN_INFO "ex_list: В списке -> Задача %d: '%s', приоритет %d", 
                task_iter->id, task_iter->name, task_iter->priority);
    }
    printk(KERN_INFO "ex_list: Список задач создан и отсортирован по приоритету.\n");
    
    return 0;
}

/* Выгрузка модуля */
static void __exit ex_list_exit(void) {
    struct task_entry *task, *tmp;
    printk(KERN_INFO "ex_list: Модуль выгружен. Задачи удаляются.\n");

    list_for_each_entry_safe(task, tmp, &task_list, list) {
        printk(KERN_INFO "ex_list: Удаление задачи %d: '%s'\n", task->id, task->name);
        list_del(&task->list);
        kfree(task);
    }
}

module_init(ex_list_init);
module_exit(ex_list_exit);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Anton Zubin");
MODULE_DESCRIPTION("Demonstration of Linux Kernel Linked Lists");
