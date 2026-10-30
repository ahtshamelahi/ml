import java.util.Random;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.TimeUnit;

class MatchTask implements Runnable {
    private final int[] balances;
    private final int p1;
    private final int p2;
    private final Random rng;

    public MatchTask(int[] balances, int p1, int p2, Random rng) {
        this.balances = balances;
        this.p1 = p1;
        this.p2 = p2;
        this.rng = rng;
    }

    @Override
    public void run() {
        String tName = Thread.currentThread().getName();
        long now = System.currentTimeMillis();

        System.out.println("Thread " + tName + " is going to start game at " + now);

        synchronized (balances) {
            int bet = Math.min(balances[p1], balances[p2]) / 5;

            if (rng.nextBoolean()) {
                balances[p1] += bet;
                balances[p2] -= bet;
            } else {
                balances[p1] -= bet;
                balances[p2] += bet;
            }

            System.out.println("Bet result: player " + p1 + " has " + balances[p1] 
                               + " vs " + p2 + " has " + balances[p2]);
        }
    }
}

public class FA24_BCS_011 {

    public static void main(String[] args) {
        if (args.length != 4) {
            System.out.println("Please provide number_of_Players initial_balance cut_Off_Value zakat_on_off");
            System.exit(1);
        }

        int totalPlayers = Integer.parseInt(args[0]);
        int startBalance = Integer.parseInt(args[1]);
        int minCutoff = Integer.parseInt(args[2]);
        int zakatFlag = Integer.parseInt(args[3]);
        int roundCount = 0;

        int cores = Runtime.getRuntime().availableProcessors();
        System.out.println("The machine that I am running on has " + cores + " cores");

        int[] wallet = new int[totalPlayers];
        for (int i = 0; i < totalPlayers; i++) {
            wallet[i] = startBalance;
        }

        Random rand = new Random();

        while (totalPlayers > 1) {
            System.out.printf("This is round# %d\n", ++roundCount);

            ExecutorService pool = Executors.newFixedThreadPool(cores);

            for (int i = 0; i < totalPlayers; i++) {
                if ((wallet[i] < minCutoff) && (zakatFlag == 0)) {
                    continue;
                }

                int opponent;
                do {
                    opponent = rand.nextInt(totalPlayers);
                } while (opponent == i || wallet[opponent] < minCutoff);

                pool.execute(new MatchTask(wallet, i, opponent, rand));

                try {
                    Thread.sleep(100);
                } catch (InterruptedException e) {
                    Thread.currentThread().interrupt();
                }
            }

            pool.shutdown();
            try {
                pool.awaitTermination(1, TimeUnit.MINUTES);
            } catch (InterruptedException e) {
                e.printStackTrace();
            }

            if (zakatFlag == 1) {
                int richest = 0, maxVal = 0, poorest = 0, zakatAmt = 0;
                boolean hasPoor = false;

                for (int i = 0; i < totalPlayers; i++) {
                    if (wallet[i] <= minCutoff) {
                        hasPoor = true;
                        poorest = i;
                        break;
                    }
                }

                if (hasPoor) {
                    maxVal = 0;
                    for (int i = 0; i < totalPlayers; i++) {
                        if (wallet[i] > maxVal) {
                            maxVal = wallet[i];
                            richest = i;
                        }
                    }
                    zakatAmt = (int) (wallet[richest] * 0.025);
                    wallet[poorest] += zakatAmt;
                    wallet[richest] -= zakatAmt;
                    System.out.println("Zakat = " + zakatAmt + " was tranfered from Player " + richest + " to " + poorest);
                }
            } else {
                int remaining = 0;
                for (int i = 0; i < totalPlayers; i++) {
                    if (wallet[i] >= minCutoff) {
                        wallet[remaining] = wallet[i];
                        remaining++;
                    } else {
                        System.out.println("Player " + i + " eliminated with balance " + wallet[i]);
                    }
                }
                totalPlayers = remaining;
            }
        }

        System.out.printf("Game finished after %d rounds\n", roundCount);
    }
}s