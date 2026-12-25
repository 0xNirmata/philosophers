# philosophers

English | [Français](README.fr.md)

A C simulation of the dining philosophers problem, with one thread per philosopher and one mutex per fork.

<!-- TODO(owner): screenshot of a terminal run, or a diagram of the philosophers, forks and monitor thread -->

## Context

This is a project from the 42 curriculum. It is a command-line program that prints each philosopher's state changes with a timestamp in milliseconds.

## How it works

Each philosopher is a thread and each fork is a mutex. A philosopher repeats three steps: take two forks and eat, sleep, think. It stops when a philosopher has died or when it has eaten the requested number of meals.

A separate monitor thread loops over the philosophers. If more than `time_to_die` milliseconds have passed since a philosopher started its last meal, the monitor sets the end flag and prints the death. A philosopher that has eaten all its meals is no longer checked.

Deadlock is avoided by the order in which forks are taken. Even-numbered and odd-numbered philosophers pick them up in opposite order, so they cannot all hold one fork while waiting for the next.

The delays use `ft_usleep`, which sleeps for half of the remaining time, busy-waits during the last millisecond, and returns early when the simulation ends.

## Dependencies

- A C compiler available as `cc`
- `make`
- POSIX threads

## Build and usage

```sh
make
```

`make clean` removes the object files, `make fclean` also removes the executable, and `make re` rebuilds from scratch.

```
./philosophers number_of_philosophers time_to_die time_to_eat time_to_sleep [meals_per_philosopher]
```

| Argument                                      | Accepted values                                        |
| --------------------------------------------- | ------------------------------------------------------ |
| `number_of_philosophers`                      | 0 to 200                                               |
| `time_to_die`, `time_to_eat`, `time_to_sleep` | milliseconds, at least 60                              |
| `meals_per_philosopher`                       | optional; without it the simulation runs until a death |

Five philosophers, seven meals each. The run ends after 35 meals with no death.

```sh
./philosophers 5 800 200 200 7
```

A `time_to_die` too short for the turn-taking. With 4 philosophers, neighbours eat in turn, so one philosopher's meals start about 400 ms apart, more than `time_to_die`. A philosopher dies at about 310 ms.

```sh
./philosophers 4 310 200 100 5
```

A single philosopher has only one fork. It dies at about 800 ms.

```sh
./philosophers 1 800 200 200 5
```

Output lines look like `801   1 died`. Which philosopher dies and the exact timestamps can change from run to run.
