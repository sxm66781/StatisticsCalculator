let calculate_mean lst =
  match lst with
  | [] -> 0.0
  | _ ->
      let sum = List.fold_left ( + ) 0 lst in
      float_of_int sum /. float_of_int (List.length lst)

let calculate_median lst =
  match lst with
  | [] -> 0.0
  | _ ->
      let sorted = List.sort compare lst in
      let n = List.length sorted in
      if n mod 2 = 0 then
        let a = List.nth sorted (n/2 - 1)
        and b = List.nth sorted (n/2) in
        float_of_int (a + b) /. 2.0
      else float_of_int (List.nth sorted (n/2))

let calculate_mode lst =
  match lst with
  | [] -> ([], 0)
  | _ ->
      let sorted = List.sort compare lst in
      let rec find_max s prev count maxf =
        match s with
        | [] -> max maxf count
        | x::xs ->
            if x = prev then find_max xs x (count+1) maxf
            else find_max xs x 1 (max maxf count)
      in
      let max_freq = find_max (List.tl sorted) (List.hd sorted) 1 1 in
      let rec collect s prev count result =
        match s with
        | [] ->
            if count = max_freq then List.rev (prev::result)
            else List.rev result
        | x::xs ->
            if x = prev then collect xs x (count+1) result
            else
              let result = if count = max_freq then prev::result else result in
              collect xs x 1 result
      in
      let modes = collect (List.tl sorted) (List.hd sorted) 1 [] in
      (modes, max_freq)

let display_results lst =
  print_endline "\n=== Statistics Calculator (OCaml - Functional) ===";
  print_string "Dataset: ";
  List.iter (fun x -> Printf.printf "%d " x) lst;
  print_endline "";
  Printf.printf "Mean: %.2f\n" (calculate_mean lst);
  Printf.printf "Median: %.2f\n" (calculate_median lst);
  let (modes, freq) = calculate_mode lst in
  Printf.printf "Mode(s) [frequency=%d]: " freq;
  List.iter (fun x -> Printf.printf "%d " x) modes;
  print_endline ""

let () =
  display_results [1;2;3;4;5;5;6;7;8;9];
  display_results [10;20;20;30;30;40];
  display_results [5;5;5;10;15;20]
