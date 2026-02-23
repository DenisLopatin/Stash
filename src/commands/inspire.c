#include "inspire.h"

#include <stdio.h>
#include <stdlib.h>

void inspire([[maybe_unused]] int argc, [[maybe_unused]] const char * const argv[], const presenter presenter) {
  constexpr size_t size = 20;

  const char * const quotes[size] = {
      "What is love? A madness most discreet, a choking gall and a preserving sweet. © William Shakespeare",
      "Circumstances make men just as much as men make circumstances. © Karl Marx",
      "We suffer more often in imagination than in reality. © Seneca",
      "To play by the rules in a world where no one follows them is madness. © Niccolò Machiavelli",
      "What does not kill us makes us stronger. © Friedrich Nietzsche",
      "Kill a butterfly, you're a villain; kill a cockroach, you're a hero. Morality is subject to aesthetics. © "
      "Friedrich Nietzsche",
      "Justice without force is powerless; force without justice is tyrannical. © Blaise Pascal",
      "The sure sign of truth is simplicity and clarity. A lie is always complex, pretentious, and wordy. © Leo "
      "Tolstoy",
      "Everything new is just well-forgotten old. © Jacques Peuchet",
      "Even if you only need a sword once in your life, you should carry it always. © Confucius",
      "And the poor beetle, that we tread upon, in corporal sufferance finds a pang as great as when a giant dies. © "
      "William Shakespeare",
      "And if you gaze long enough into an abyss, the abyss will gaze back into you. © Friedrich Nietzsche",
      "It is better to be a warrior in a garden than a gardener in a war. © Eastern proverb",
      "Ask, and it will be given to you... © Jesus Christ (Gospel of Matthew)",
      "The general who wins a battle makes many calculations in his temple ere the battle is fought. © Sun Tzu",
      "Victories are quickly forgotten; defeats are remembered for centuries. © Historical aphorism",
      "Having reached the absolute and stepped beyond it, you find yourself at the beginning once again. © Dao motifs",
      "Vows made in storms are forgotten in calms. © Thomas Fuller",
      "A lie told with confidence sounds more convincing than a truth told with doubt. © Unknown author",
      "Discipline is the mother of victory. © Alexander Suvorov",
  };

  const size_t position = random() % size;
  const char * const quote = quotes[position];

  presenter(quote);
}
