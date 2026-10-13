#include <stdio.h>
#include <stdlib.h>

#include "cmd_inspire.h"

int cmd_inspire([[maybe_unused]] int argc, [[maybe_unused]] const char * const argv[],
                [[maybe_unused]] App * const app) {
  constexpr size_t size = 20;

  const char * const quotes[size] = {
      "What is love? A madness most discreet, a choking gall and a preserving sweet.",
      "Circumstances make men just as much as men make circumstances.",
      "We suffer more often in imagination than in reality.",
      "To play by the rules in a world where no one follows them is madness.",
      "What does not kill us makes us stronger.",
      "Kill a butterfly, you're a villain; kill a cockroach, you're a hero. Morality is subject to aesthetics.",
      "Justice without force is powerless; force without justice is tyrannical.",
      "The sure sign of truth is simplicity and clarity. A lie is always complex, pretentious, and wordy.",
      "Everything new is just well-forgotten old.",
      "Even if you only need a sword once in your life, you should carry it always.",
      "And the poor beetle, that we tread upon, in corporal sufferance finds a pang as great as when a giant dies.",
      "And if you gaze long enough into an abyss, the abyss will gaze back into you.",
      "It is better to be a warrior in a garden than a gardener in a war.",
      "Ask, and it will be given to you...",
      "The general who wins a battle makes many calculations in his temple ere the battle is fought.",
      "Victories are quickly forgotten; defeats are remembered for centuries.",
      "Having reached the absolute and stepped beyond it, you find yourself at the beginning once again.",
      "Vows made in storms are forgotten in calms.",
      "A lie told with confidence sounds more convincing than a truth told with doubt.",
      "Discipline is the mother of victory.",
  };

  const size_t position = random() % size;
  const char * const quote = quotes[position];

  puts(quote);

  return 0;
}
