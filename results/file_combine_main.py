import pandas as pd
import glob
import os

def combine_simulation_files():
    """
    Finds all individual Geant4 result CSVs in the 'results/' directory,
    correctly handles the Geant4 header format, combines the data, and
    saves the final master dataset.
    """
    input_directory = 'results/'
    output_filepath = 'master_results.csv'

    # --- THIS IS THE FIX, PART 1 ---
    # We explicitly define the column names, exactly as they are in the
    # Geant4 file's '#column' metadata.
    column_names = [
        "EventID",
        "TrackID",
        "DetectorID",
        "x_m",
        "y_m",
        "z_m"
    ]

    search_pattern = os.path.join(input_directory, '*.csv')
    csv_files = glob.glob(search_pattern)

    if not csv_files:
        print(f"Error: No CSV files found in '{input_directory}'.")
        return

    print(f"Found {len(csv_files)} simulation files to combine...")

    all_dataframes = []

    for filepath in csv_files:
        filename = os.path.basename(filepath)
        print(f"  -> Reading: {filename}")

        try:
            # --- THIS IS THE FIX, PART 2 ---
            # We now use the 'names' parameter to assign our column names.
            # The 'comment' parameter still correctly skips the metadata lines.
            df = pd.read_csv(filepath, comment='#', names=column_names)
            all_dataframes.append(df)
        except pd.errors.EmptyDataError:
            print(f"      Warning: {filename} is empty and will be skipped.")

    if not all_dataframes:
        print("Error: All found CSV files were empty. No master file created.")
        return

    print("\nCombining all dataframes into a single master dataset...")
    master_df = pd.concat(all_dataframes, ignore_index=True)

    # Sort the final dataset for clean, organized data.
    master_df.sort_values(by=['EventID', 'TrackID'], inplace=True)

    print(f"\nTotal hits in final dataset: {len(master_df)}")
    print(f"Final dataset shape: {master_df.shape}")

    print(f"Saving to master CSV file: {output_filepath}...")
    master_df.to_csv(output_filepath, index=False)

    print("\nData combination complete!")
    print(f"Your final dataset is saved as '{output_filepath}'")


if __name__ == "__main__":
    combine_simulation_files()